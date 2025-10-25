#ifndef ANTI_CRC_CRC32_H
#define ANTI_CRC_CRC32_H

#include <stddef.h>
#include "compat.h"

void crc32_build_table(U32 table[256]);
U32 crc32_standard(const unsigned char* data, size_t len);
U32 crc32_linear(const unsigned char* data, size_t len);
U32 crc32_influence_bit(int totalLen, int pos, int bitIndex);
U32 crc32_standard_zeros(size_t len);
U32 crc32_standard_influence_bit(int totalLen, int pos, int bitIndex);

#endif
