#include "../include/common.h"

extern void FUN_0033f940(u64, u8 *, u8 *, u8 *, u8 *);

u32 FUN_0033f980(u64 color) {
    u8 c[4];

    FUN_0033f940(color, &c[0], &c[1], &c[2], &c[3]);
    return (c[0] << 24) | (c[3] << 16) | (c[2] << 8) | c[1];
}
