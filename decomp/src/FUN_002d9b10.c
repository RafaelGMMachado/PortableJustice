#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef int s64_ __attribute__((mode(DI)));

typedef struct {
    s32 hero;
    u8 pad4[0x6C - 4];
    void *actor;
    u8 pad70[0xB8 - 0x70];
} Player;

extern Player D_006C2D60[];
extern char D_003F9B38[];
extern void FUN_002d99a0(const char *name);
extern s64_ actor_get_flags(void *actor);

void FUN_002d9b10(void *self, const char *first, s32 player, const char *s10, const char *s2, const char *s14,
                  const char *s4, const char *s9, const char *s5, const char *s7_8, const char *s11,
                  const char *s12, const char *s1, const char *s13, const char *s0, const char *s3,
                  const char *s6)
{
    const char *s;

    FUN_002d99a0(first);
    if (D_006C2D60[0].actor == 0 || D_006C2D60[1].actor == 0) {
        return;
    }
    if (actor_get_flags(D_006C2D60[0].actor) & 0x800000) {
        return;
    }
    if (actor_get_flags(D_006C2D60[1].actor) & 0x800000) {
        return;
    }
    switch (D_006C2D60[player].hero) {
    case 10:
        s = s10;
        break;
    case 2:
        s = s2;
        break;
    case 14:
        s = s14;
        break;
    case 4:
        s = s4;
        break;
    case 9:
        s = s9;
        break;
    case 5:
        s = s5;
        break;
    case 7:
        s = s7_8;
        break;
    case 8:
        s = s7_8;
        break;
    case 11:
        s = s11;
        break;
    case 12:
        s = s12;
        break;
    case 1:
        s = s1;
        break;
    case 13:
        s = s13;
        break;
    case 0:
        s = s0;
        break;
    case 3:
        s = s3;
        break;
    case 6:
        s = s6;
        break;
    default:
        s = D_003F9B38;
        break;
    }
    if (*s) {
        FUN_002d99a0(s);
    }
}
