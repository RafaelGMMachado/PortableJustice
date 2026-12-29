#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

/* Para a vibracao dos dois controles (libpad; nomes sao hipoteses). */
typedef struct Sent { s32 big, small; } Sent;

asm(".extern D_003F9EB0, 2");
extern u8 D_003FBF60[6];
extern Sent D_006D1140[2];
extern s8 D_003F9EB0[2];
extern void FUN_0031cde8(s32, s32 *, s32 *);
extern s32 scePadSetActDirect(s32, s32, u8 *);

void pad_stop_vibration(void)
{
    s32 i;

    D_003FBF60[0] = 0;
    D_003FBF60[1] = 0;
    for (i = 0; i < 2; i++) {
        s32 port, slot;
        D_006D1140[i].small = D_003FBF60[0];
        D_006D1140[i].big = D_003FBF60[1];
        FUN_0031cde8(i, &port, &slot);
        if (slot < D_003F9EB0[port])
            scePadSetActDirect(port, slot, D_003FBF60);
    }
}
