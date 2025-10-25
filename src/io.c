#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int read_file_all(const char* path, unsigned char** data, size_t* len) {
    FILE* f = fopen(path, "rb");
    long sz;
    size_t rd;
    if (!f) return 0;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return 0; }
    sz = ftell(f);
    if (sz < 0) { fclose(f); return 0; }
    if (fseek(f, 0, SEEK_SET) != 0) { fclose(f); return 0; }
    *len = (size_t)sz;
    *data = (unsigned char*)malloc(*len);
    if (*len > 0 && !*data) { fclose(f); return 0; }
    rd = (*len > 0) ? fread(*data, 1, *len, f) : 0;
    fclose(f);
    if (rd != *len) { free(*data); *data = NULL; *len = 0; return 0; }
    return 1;
}

int write_file_all(const char* path, const unsigned char* data, size_t len, int overwrite) {
    FILE* test;
    FILE* f;
    size_t wr;
    if (!overwrite) {
        test = fopen(path, "rb");
        if (test) { fclose(test); return 0; }
    }
    f = fopen(path, "wb");
    if (!f) return 0;
    wr = (len > 0) ? fwrite(data, 1, len, f) : 0;
    fclose(f);
    return wr == len;
}

int make_backup_with_timestamp(const char* path, char* out_path, size_t out_size) {
    time_t t = time(NULL);
    struct tm* lt = localtime(&t);
    char stamp[32];
    size_t need;
    if (!lt) return 0;
    sprintf(stamp, ".bak_%04d%02d%02d_%02d%02d%02d",
            lt->tm_year + 1900, lt->tm_mon + 1, lt->tm_mday,
            lt->tm_hour, lt->tm_min, lt->tm_sec);
    need = strlen(path) + strlen(stamp) + 1;
    if (need > out_size) return 0;
    strcpy(out_path, path);
    strcat(out_path, stamp);
    return 1;
}
