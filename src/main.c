#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "patcher.h"

#ifdef _WIN32
#  include <windows.h>
#  include <tlhelp32.h>
#  include <tchar.h>
#endif

/* forward decl */
static void print_full_usage_localized(void);

/* localized usage (UTF-8) */
static const char* usage_text_en =
"AntiCRC CRC Patcher (pure C) - Author: aCr/UpK\r\n"
"Usage:\r\n"
"  AntiCRC_CrcPatcher_C --file <path> --target <hex8> [--offset <int>] [--out <newfile>] [--dry-run] [--quiet]\r\n\r\n"
"  --file, -f     input file path\r\n"
"  --target, -t   target CRC32 (8 hex digits, e.g. E96B48DE or 0xE96B48DE)\r\n"
"  --offset, -o   4-byte patch start offset: >=0 from head (0-based); <0 from tail (-4 is last 4 bytes);\r\n"
"                 if not specified, append 4 bytes at end and patch them.\r\n"
"  --out          write to new file (do not overwrite if exists; no backup)\r\n"
"  --dry-run, -n  compute and print only; no file written\r\n"
"  --quiet,  -q   less output\r\n";

static const char* usage_text_zh =
"AntiCRC CRC Patcher (纯 C) - 作者: aCr/UpK\r\n"
"用法:\r\n"
"  AntiCRC_CrcPatcher_C --file <路径> --target <8位十六进制> [--offset <整数>] [--out <新文件>] [--dry-run] [--quiet]\r\n\r\n"
"  --file, -f     输入文件路径\r\n"
"  --target, -t   目标 CRC32（8 位十六进制，如 E96B48DE 或 0xE96B48DE）\r\n"
"  --offset, -o   4 字节补丁起始偏移：>=0 从文件头 0-based；<0 从文件尾（-4 表示最后 4 字节）；\r\n"
"                 未指定时会在文件末尾追加 4 字节并在该处修补。\r\n"
"  --out          输出到新文件（若已存在则报错；不创建备份）\r\n"
"  --dry-run, -n  仅演示计算，不写入任何文件\r\n"
"  --quiet,  -q   减少打印\r\n";

/* helpers */
static int is_zh_locale(void) {
#ifdef _WIN32
    LANGID id = GetUserDefaultLangID();
    return ((id & 0xFF) == 0x04);
#else
    const char* lang = getenv("LANG");
    if (!lang) return 0;
    return (strstr(lang, "zh") || strstr(lang, "ZH")) ? 1 : 0;
#endif
}

static int has_console_attached(void) {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == NULL || hOut == INVALID_HANDLE_VALUE) return 0;
    DWORD t = GetFileType(hOut);
    return (t == FILE_TYPE_CHAR) ? 1 : 0;
#else
    return 1;
#endif
}

/* ASCII endswith (case-insensitive) */
static int endswith_icase(const char* s, const char* suf) {
    int ls, lt, i;
    if (!s || !suf) return 0;
    ls = (int)strlen(s);
    lt = (int)strlen(suf);
    if (lt > ls) return 0;
    for (i = 0; i < lt; ++i) {
        char a = s[ls - lt + i];
        char b = suf[i];
        if (a >= 'A' && a <= 'Z') a = (char)(a - 'A' + 'a');
        if (b >= 'A' && b <= 'Z') b = (char)(b - 'A' + 'a');
        if (a != b) return 0;
    }
    return 1;
}

#ifdef _WIN32
/* TCHAR variant for Windows */
static int endswith_icase_t(const TCHAR* s, const TCHAR* suf) {
    int ls = 0, lt = 0, i;
    const TCHAR *p = s, *q = suf;
    if (!s || !suf) return 0;
    while (p && *p) { ++ls; ++p; }
    while (q && *q) { ++lt; ++q; }
    if (lt > ls) return 0;
    for (i = 0; i < lt; ++i) {
        TCHAR a = s[ls - lt + i];
        TCHAR b = suf[i];
        if (a >= 'A' && a <= 'Z') a = (TCHAR)(a - 'A' + 'a');
        if (b >= 'A' && b <= 'Z') b = (TCHAR)(b - 'A' + 'a');
        if (a != b) return 0;
    }
    return 1;
}
#endif

#ifdef _WIN32
/* Explorer detection */
static int launched_from_explorer(void) {
    DWORD cur = GetCurrentProcessId();
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    PROCESSENTRY32 pe;
    DWORD ppid = 0;
    TCHAR parentExe[MAX_PATH];
    int found = 0;

    if (snap == INVALID_HANDLE_VALUE) return 0;

    pe.dwSize = sizeof(PROCESSENTRY32);
    if (Process32First(snap, &pe)) {
        do {
            if (pe.th32ProcessID == cur) {
                ppid = pe.th32ParentProcessID;
                break;
            }
        } while (Process32Next(snap, &pe));
    }

    if (ppid != 0) {
        pe.dwSize = sizeof(PROCESSENTRY32);
        if (Process32First(snap, &pe)) {
            do {
                if (pe.th32ProcessID == ppid) {
                    size_t n = 0;
                    while (n < (size_t)MAX_PATH - 1 && pe.szExeFile[n]) {
                        parentExe[n] = pe.szExeFile[n];
                        ++n;
                    }
                    parentExe[n] = 0;
                    found = 1;
                    break;
                }
            } while (Process32Next(snap, &pe));
        }
    }

    CloseHandle(snap);
    if (!found) return 0;
    return endswith_icase_t(parentExe, TEXT("explorer.exe"));
}
#endif

#ifdef _WIN32
/* UTF-8 -> codepage into caller buffer */
static void utf8_to_cp_into(const char* s, UINT cp, char* out, int outcap) {
    if (!out || outcap <= 0) return;
    out[0] = '\0';
    if (!s) return;
    {
        wchar_t wbuf[4096];
        int wlen = MultiByteToWideChar(65001, 0, s, -1, wbuf, 4096);
        if (wlen <= 0) {
            int i; for (i = 0; i < outcap-1 && s[i]; ++i) out[i] = s[i];
            out[i] = '\0'; return;
        }
        if (WideCharToMultiByte(cp, 0, wbuf, -1, out, outcap, NULL, NULL) <= 0) {
            int i; for (i = 0; i < outcap-1 && s[i]; ++i) out[i] = s[i];
            out[i] = '\0';
        }
    }
}
#endif

static void print_full_usage_localized(void) {
    if (is_zh_locale()) {
#ifdef _WIN32
        UINT cp = GetConsoleOutputCP();
        char tmp[4096];
        utf8_to_cp_into(usage_text_zh, cp, tmp, sizeof(tmp));
        printf("%s", tmp);
#else
        printf("%s", usage_text_zh);
#endif
    } else {
#ifdef _WIN32
        UINT cp = GetConsoleOutputCP();
        char tmp[4096];
        utf8_to_cp_into(usage_text_en, cp, tmp, sizeof(tmp));
        printf("%s", tmp);
#else
        printf("%s", usage_text_en);
#endif
    }
}

static void print_help(void) {
    print_full_usage_localized();
    return;
}

int main(int argc, char** argv) {
    const char* filePath = NULL;
    const char* target = NULL;
    int hasOffset = 0;
    int offset = 0;
    int dryRun = 0;
    int quiet = 0;
    const char* outPath = NULL;
    int i;

    if (argc <= 1) {
#ifdef _WIN32
        int showGui = launched_from_explorer() || !has_console_attached();
        if (showGui) {
            char msgBuf[4096];
            char titleBuf[256];
            const char* msgSrc = is_zh_locale() ? usage_text_zh : usage_text_en;
            const char* titleSrc = is_zh_locale() ? "AntiCRC CRC Patcher (纯 C) - aCr/UpK" : "AntiCRC CRC Patcher (pure C) - aCr/UpK";
            utf8_to_cp_into(msgSrc, GetACP(), msgBuf, sizeof(msgBuf));
            utf8_to_cp_into(titleSrc, GetACP(), titleBuf, sizeof(titleBuf));
            MessageBoxA(NULL, msgBuf, titleBuf, MB_ICONINFORMATION | MB_OK);
        }
#endif
        print_help();
        return 0;
    }

    for (i = 1; i < argc; ++i) {
        const char* a = argv[i];
        if (strcmp(a, "--help") == 0 || strcmp(a, "-h") == 0) {
            print_help(); return 0;
        } else if (strcmp(a, "--file") == 0 || strcmp(a, "-f") == 0) {
            if (i + 1 >= argc) { fprintf(stderr, "ERROR: missing value for %s\n", a); return 1; }
            filePath = argv[++i];
        } else if (strcmp(a, "--target") == 0 || strcmp(a, "-t") == 0) {
            if (i + 1 >= argc) { fprintf(stderr, "ERROR: missing value for %s\n", a); return 1; }
            target = argv[++i];
        } else if (strcmp(a, "--offset") == 0 || strcmp(a, "-o") == 0) {
            if (i + 1 >= argc) { fprintf(stderr, "ERROR: missing value for %s\n", a); return 1; }
            offset = atoi(argv[++i]);
            hasOffset = 1;
        } else if (strcmp(a, "--out") == 0) {
            if (i + 1 >= argc) { fprintf(stderr, "ERROR: missing value for %s\n", a); return 1; }
            outPath = argv[++i];
        } else if (strcmp(a, "--dry-run") == 0 || strcmp(a, "-n") == 0) {
            dryRun = 1;
        } else if (strcmp(a, "--quiet") == 0 || strcmp(a, "-q") == 0) {
            quiet = 1;
        } else {
            fprintf(stderr, "ERROR: unknown argument: %s\n", a);
            return 1;
        }
    }

    if (!filePath) { fprintf(stderr, "ERROR: missing --file\n"); return 1; }
    if (!target)   { fprintf(stderr, "ERROR: missing --target\n"); return 1; }

    if (!patch_file_to_target(filePath, target, hasOffset, offset, dryRun, quiet, outPath)) {
        return 1;
    }
    return 0;
}
