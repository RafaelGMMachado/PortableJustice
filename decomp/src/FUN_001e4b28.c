#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 PlayerStateKnockBack_v1(s32);                                /* extern */
extern s32 D_003F736C;

void PlayerBotStateKnockBack_v1(void *arg0) {
    (*(s32 *)((char *)arg0 + 0x1C)) = 0;
    (*(s32 *)((char *)arg0 + 0x4)) = (s32) D_003F736C;
    PlayerStateKnockBack_v1((*(s32 *)((char *)arg0 + 0x0)) + 0x568);
}