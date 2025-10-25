#ifndef ANTI_CRC_IO_H
#define ANTI_CRC_IO_H

#include <stddef.h>

int read_file_all(const char* path, unsigned char** data, size_t* len);
int write_file_all(const char* path, const unsigned char* data, size_t len, int overwrite);
int make_backup_with_timestamp(const char* path, char* out_path, size_t out_size);

#endif
