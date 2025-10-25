#include "crc32.h"

static U32 crc_poly(void) { return 0xEDB88320u; }

void crc32_build_table(U32 table[256]) {
    U32 i, j;
    for (i = 0; i < 256u; ++i) {
        U32 c = i;
        for (j = 0; j < 8; ++j) {
            if (c & 1u) c = (c >> 1) ^ crc_poly();
            else c >>= 1;
        }
        table[i] = c;
    }
}

U32 crc32_standard(const unsigned char* data, size_t len) {
    static U32 T[256];
    static int inited = 0;
    U32 c = 0xFFFFFFFFu;
    size_t i;
    if (!inited) { crc32_build_table(T); inited = 1; }
    for (i = 0; i < len; ++i) {
        U32 idx = (c ^ data[i]) & 0xFFu;
        c = T[idx] ^ (c >> 8);
    }
    return c ^ 0xFFFFFFFFu;
}

U32 crc32_linear(const unsigned char* data, size_t len) {
    static U32 T[256];
    static int inited = 0;
    U32 c = 0u;
    size_t i;
    if (!inited) { crc32_build_table(T); inited = 1; }
    for (i = 0; i < len; ++i) {
        U32 idx = (c ^ data[i]) & 0xFFu;
        c = T[idx] ^ (c >> 8);
    }
    return c;
}

U32 crc32_influence_bit(int totalLen, int pos, int bitIndex) {
    static U32 T[256];
    static int inited = 0;
    U32 c = 0u;
    int i;
    if (!inited) { crc32_build_table(T); inited = 1; }
    for (i = 0; i < totalLen; ++i) {
        unsigned char b = (i == pos) ? (unsigned char)(1u << bitIndex) : 0;
        U32 idx = (c ^ b) & 0xFFu;
        c = T[idx] ^ (c >> 8);
    }
    return c;
}


U32 crc32_standard_zeros(size_t len) {
    static U32 T[256];
    static int inited = 0;
    U32 c = 0xFFFFFFFFu;
    size_t i;
    if (!inited) { crc32_build_table(T); inited = 1; }
    for (i = 0; i < len; ++i) {
        U32 idx = (c ^ 0u) & 0xFFu;
        c = T[idx] ^ (c >> 8);
    }
    return c ^ 0xFFFFFFFFu;
}

U32 crc32_standard_influence_bit(int totalLen, int pos, int bitIndex) {
    static U32 T[256];
    static int inited = 0;
    U32 c = 0xFFFFFFFFu;
    int i;
    if (!inited) { crc32_build_table(T); inited = 1; }
    for (i = 0; i < totalLen; ++i) {
        unsigned char b = (i == pos) ? (unsigned char)(1u << bitIndex) : 0;
        U32 idx = (c ^ b) & 0xFFu;
        c = T[idx] ^ (c >> 8);
    }
    return c ^ 0xFFFFFFFFu;
}
