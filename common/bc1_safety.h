#ifndef ROGUE_BC1_SAFETY_H
#define ROGUE_BC1_SAFETY_H
#include <stdint.h>
#include <stddef.h>

/* BC1 uses endpoint ordering to choose opaque or three-colour/alpha mode.
 * Preserve that mode and the meaning of each index when swapping endpoints. */
static inline void rogue_bc1_endpoints(uint16_t original0, uint16_t original1,
                                       uint32_t *a, uint32_t *b, uint32_t *indices) {
    uint32_t tmp;
    if (original0 > original1) {
        if (*a == *b) { if (*b) --*b; else ++*a; }
        if (*a < *b) { tmp = *a; *a = *b; *b = tmp; *indices ^= UINT32_C(0x55555555); }
    } else if (*a > *b) {
        tmp = *a; *a = *b; *b = tmp;
        /* Swap 0 and 1 only. 2 is the average and 3 is transparent. */
        *indices ^= (~(*indices >> 1)) & UINT32_C(0x55555555);
    }
}
static inline int rogue_bc1_pitch(unsigned width, unsigned height, size_t pitch, size_t *row, size_t *rows) {
    if (!width || !height) return 0;
    *row = (((size_t)width + 3) / 4) * 8;
    *rows = ((size_t)height + 3) / 4;
    return pitch >= *row && *rows <= SIZE_MAX / *row && (*rows == 1 || pitch <= (SIZE_MAX - *row) / (*rows - 1));
}
#endif
