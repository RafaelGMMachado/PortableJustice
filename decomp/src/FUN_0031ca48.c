#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

/* Le um controle (libpad): botoes e alavancas; liga o modo analogico quando preciso. */
typedef struct {
    u16 buttons;
    u8 lx, ly;      /* 0x02 */
    u8 rx, ry;      /* 0x04 */
    u8 l2, r2;      /* 0x06 */
} PadOut;

asm(".extern D_003F9EB0, 2");
asm(".extern D_003F9EB8, 6");
extern s8 D_003F9EB0[2];
extern u8 D_003F9EB8[6];
extern s8 D_003FBF68[2];
extern u8 D_006D1100[2][32];
extern void FUN_0031cde8(s32, s32 *, s32 *);
extern s32 FUN_0034b0e8(s32, s32, u8 *);
extern s32 FUN_0034b238(s32, s32, s32, s32);
extern s32 FUN_0034b3b8(s32, s32, u8 *);
extern s32 FUN_0034b540(s32, s32);
extern s32 FUN_0034b5c0(s32, s32);

s32 pad_read(s32 pad, PadOut *out)
{
    s32 port, slot;
    s32 n;

    FUN_0031cde8(pad, &port, &slot);
    if (slot < D_003F9EB0[port])
        n = FUN_0034b0e8(port, slot, D_006D1100[pad]);
    else
        n = 0;
    out->rx = 0x80;
    out->ry = 0x80;
    out->lx = 0x80;
    out->ly = 0x80;
    if (n > 0) {
        if ((D_006D1100[pad][1] & 0xF0) != 0x70) {
            FUN_0034b238(port, slot, 1, 3);
            D_003FBF68[pad] = 1;
            return 0;
        }
        if (D_003FBF68[pad]) {
            FUN_0034b3b8(port, slot, D_003F9EB8);
            D_003FBF68[pad] = 0;
            return 0;
        }
        if (D_006D1100[pad][1] != 0x79 && FUN_0034b540(port, slot) == 1) {
            FUN_0034b5c0(port, slot);
            return 0;
        }
        out->buttons = ~((D_006D1100[pad][2] << 8) | D_006D1100[pad][3]);
        out->rx = D_006D1100[pad][4];
        out->ry = D_006D1100[pad][5];
        out->lx = D_006D1100[pad][6];
        out->ly = D_006D1100[pad][7];
        out->l2 = D_006D1100[pad][16];
        out->r2 = D_006D1100[pad][17];
        return 1;
    }
    return 0;
}
