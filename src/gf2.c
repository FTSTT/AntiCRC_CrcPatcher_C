#include "gf2.h"

int gf2_gauss_32x32(U32 rows[32], U32 b, U32* xbits) {
    U32 rhs[32];
    int i, col, r;
    int leadcol[32];
    U32 x = 0u;

    for (i = 0; i < 32; ++i) {
        rhs[i] = (b >> i) & 1u;
        leadcol[i] = -1;
    }

    r = 0;
    for (col = 0; col < 32 && r < 32; ++col) {
        int pivot = -1;
        for (i = r; i < 32; ++i) {
            if (rows[i] & (1u << col)) { pivot = i; break; }
        }
        if (pivot == -1) continue;
        if (pivot != r) {
            U32 tmp = rows[r]; rows[r] = rows[pivot]; rows[pivot] = tmp;
            tmp = rhs[r]; rhs[r] = rhs[pivot]; rhs[pivot] = tmp;
        }
        for (i = 0; i < 32; ++i) {
            if (i != r && (rows[i] & (1u << col))) {
                rows[i] ^= rows[r];
                rhs[i] ^= rhs[r];
            }
        }
        leadcol[r] = col;
        ++r;
    }

    for (i = r; i < 32; ++i) {
        if (rows[i] == 0u && rhs[i] != 0u) return 0;
    }

    for (i = r - 1; i >= 0; --i) {
        int lc = leadcol[i];
        U32 sum = 0u;
        U32 rowmask;
        int k;
        if (lc < 0) continue;
        rowmask = rows[i] & (~(1u << lc));
        for (k = lc + 1; k < 32; ++k) {
            if (rowmask & (1u << k)) {
                sum ^= ((x >> k) & 1u);
            }
        }
        if (((rhs[i] ^ sum) & 1u) != 0u) x |= (1u << lc);
    }

    *xbits = x;
    return 1;
}
