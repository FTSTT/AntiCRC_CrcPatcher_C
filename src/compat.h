#ifndef ANTI_CRC_COMPAT_H
#define ANTI_CRC_COMPAT_H

#include <limits.h>
#if UINT_MAX == 0xFFFFFFFFu
typedef unsigned int U32;
#else
typedef unsigned long U32;
#endif

#endif /* ANTI_CRC_COMPAT_H */
