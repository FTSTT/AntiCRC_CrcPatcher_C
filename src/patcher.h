#ifndef ANTI_CRC_PATCHER_H
#define ANTI_CRC_PATCHER_H

#include "compat.h"

int patch_file_to_target(const char* filePath,
                         const char* targetHex,
                         int hasOffset,
                         int offset,
                         int dryRun,
                         int quiet,
                         const char* outPath);

#endif
