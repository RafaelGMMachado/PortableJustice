/* Aproxima o volume atual do alvo, a passos de 0,01. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

extern f32 D_003F7F88;
extern f32 D_003F7FC0;
asm(".extern D_003F7F88, 4");
asm(".extern D_003F7FC0, 4");
extern char D_003D32E8[];
extern char D_004D5B28[];
extern s32 D_003F7380;

void FUN_001a1278(void);
void stream_state(s32);
s32 lib_strcmp(const char *, const char *);

void FUN_001a2540(void) {
    f32 old = D_003F7F88;

    stream_state(1);
    D_003F7FC0 += 1.0f / 60.0f;
    if (D_003F7FC0 > 1.0f) D_003F7FC0 = 1.0f;
    if (D_003F7F88 > D_003F7FC0) {
        D_003F7F88 -= 0.01f;
        if (D_003F7F88 < D_003F7FC0) D_003F7F88 = D_003F7FC0;
    }
    if (D_003F7F88 < D_003F7FC0) {
        D_003F7F88 += 0.01f;
        if (D_003F7FC0 < D_003F7F88) D_003F7F88 = D_003F7FC0;
    }
    if (lib_strcmp(D_003D32E8, D_004D5B28) == 0) {
        if (D_003F7380 != 9) D_003F7F88 = 0.0f;
    }
    if (D_003F7F88 != old) FUN_001a1278();
}
