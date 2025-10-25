#include "patcher.h"
#include "crc32.h"
#include "gf2.h"
#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int parse_hex_u32(const char* s, U32* out) {
    const char* p = s;
    U32 val = 0u;
    int i;
    if (!p) return 0;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') ++p;
    if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) p += 2;
    for (i = 0; i < 8; ++i) {
        char c = p[i];
        U32 d;
        if (!c) return 0;
        if (c >= '0' && c <= '9') d = (U32)(c - '0');
        else if (c >= 'a' && c <= 'f') d = 10u + (U32)(c - 'a');
        else if (c >= 'A' && c <= 'F') d = 10u + (U32)(c - 'A');
        else return 0;
        val = (val << 4) | d;
    }
    if (p[8] != '\0') return 0;
    *out = val;
    return 1;
}

int patch_file_to_target(const char* filePath,
                         const char* targetHex,
                         int hasOffset,
                         int offset,
                         int dryRun,
                         int quiet,
                         const char* outPath) {
    unsigned char* data = NULL;
    size_t N = 0;
    unsigned char* original = NULL;
    size_t origN = 0;
    size_t start = 0;
    int appended = 0;
    unsigned char oldPatch[4] = {0,0,0,0};
    unsigned char newPatch[4] = {0,0,0,0};
    U32 targetCrc = 0u;
    U32 need, finalCrc, crc_current, crc_zero;
    U32 rows[32];
    int col, j, k, r;
    U32 xbits = 0u;

    if (!parse_hex_u32(targetHex, &targetCrc)) {
        fprintf(stderr, "ERROR: invalid --target (expect 8 hex digits)\n");
        return 0;
    }
    if (!read_file_all(filePath, &data, &N)) {
        fprintf(stderr, "ERROR: cannot read file: %s\n", filePath);
        return 0;
    }

    origN = N;
    original = (unsigned char*)malloc(origN);
    if (origN > 0 && !original) { free(data); fprintf(stderr, "ERROR: OOM\n"); return 0; }
    if (origN > 0) memcpy(original, data, origN);

    if (!hasOffset) {
        unsigned char* resized = (unsigned char*)realloc(data, N + 4);
        if (!resized) { free(original); free(data); fprintf(stderr, "ERROR: OOM\n"); return 0; }
        data = resized;
        start = N;
        data[N] = data[N+1] = data[N+2] = data[N+3] = 0;
        N += 4;
        appended = 1;
    } else {
        if (offset >= 0) start = (size_t)offset;
        else {
            long long tmp = (long long)N + (long long)offset;
            if (tmp < 0) { free(original); free(data); fprintf(stderr, "ERROR: offset out of range\n"); return 0; }
            start = (size_t)tmp;
        }
        if (start + 3 >= N) { free(original); free(data); fprintf(stderr, "ERROR: offset out of range or not enough room for 4 bytes\n"); return 0; }
    }

    for (j = 0; j < 4; ++j) oldPatch[j] = data[start + j];
    crc_current = crc32_standard(data, N);
    need = targetCrc ^ crc_current;
    crc_zero = crc32_standard_zeros(N);
    for (r = 0; r < 32; ++r) rows[r] = 0u;
    col = 0;
    for (j = 0; j < 4; ++j) {
        for (k = 0; k < 8; ++k) {
            U32 f_bit = crc32_standard_influence_bit((int)N, (int)(start + j), k);
            U32 v = f_bit ^ crc_zero; /* delta vs zero-message CRC */
            for (r = 0; r < 32; ++r) {
                if ((v >> r) & 1u) rows[r] |= (1u << col);
            }
            ++col;
        }
    }

    if (!gf2_gauss_32x32(rows, need, &xbits)) {
        free(original); free(data);
        fprintf(stderr, "ERROR: rank-deficient patch window, try another offset\n");
        return 0;
    }

    for (j = 0; j < 4; ++j) {
        U32 v = 0u;
        for (k = 0; k < 8; ++k) {
            int bitIndex = j * 8 + k;
            if ((xbits >> bitIndex) & 1u) v |= (1u << k);
        }
        newPatch[j] = (unsigned char)((oldPatch[j] ^ v) & 0xFFu);
        data[start + j] = newPatch[j];
    }

    finalCrc = crc32_standard(data, N);
    if (finalCrc != targetCrc) {
        free(original); free(data);
        fprintf(stderr, "ERROR: verification failed (expected 0x%08X, got 0x%08X)\n", (unsigned)targetCrc, (unsigned)finalCrc);
        return 0;
    }

    if (!dryRun) {
        if (outPath && outPath[0]) {
            if (!write_file_all(outPath, data, N, 0)) {
                free(original); free(data);
                fprintf(stderr, "ERROR: cannot write out file (exists or write failed): %s\n", outPath);
                return 0;
            }
        } else {
            char bakPath[1024];
            if (!make_backup_with_timestamp(filePath, bakPath, sizeof(bakPath))) {
                free(original); free(data);
                fprintf(stderr, "ERROR: cannot form backup path\n");
                return 0;
            }
            if (!write_file_all(bakPath, original, origN, 0)) {
                free(original); free(data);
                fprintf(stderr, "ERROR: cannot write backup file: %s\n", bakPath);
                return 0;
            }
            if (!write_file_all(filePath, data, N, 1)) {
                free(original); free(data);
                fprintf(stderr, "ERROR: cannot write target file: %s\n", filePath);
                return 0;
            }
        }
    }

    if (!quiet) {
        printf("File: %s\n", filePath);
        printf("Length: %u bytes (appended: %s)\n", (unsigned)N, appended ? "true" : "false");
        printf("Offset: %u (0-based)\n", (unsigned)start);
        printf("Target CRC32: 0x%08X\n", (unsigned)targetCrc);
        printf("Old patch: %02X %02X %02X %02X\n", oldPatch[0], oldPatch[1], oldPatch[2], oldPatch[3]);
        printf("New patch: %02X %02X %02X %02X\n", newPatch[0], newPatch[1], newPatch[2], newPatch[3]);
        printf("Result CRC32: 0x%08X  OK\n", (unsigned)finalCrc);
        if (dryRun) printf("(dry-run: no file written)\n");
        if (outPath && outPath[0] && !dryRun) printf("Written to: %s\n", outPath);
    }

    free(original);
    free(data);
    return 1;
}
