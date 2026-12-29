/* Reinicia os dados dos dois jogadores. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Slot {
    s32 f00;
    s8 f04, f05, f06, f07, f08;
    f32 f0C, f10;
    s32 f14, f18;
    char p1C[0x28];
    f32 f44, f48;
    s32 f4C, f50, f54, f58, f5C, f60, f64;
    s8 f68, f69;
    s32 f6C, f70, f74;
    s8 f78;
    s32 f7C, f80;
    f32 f84;
    char p88[0x30];
} Slot;

extern Slot D_006C2D60[2];
extern s32 D_00575A38[][8];
extern s32 D_00575A78[][8];
extern s32 D_003FABF0;
extern void *lib_memset(void *, s32, s32);
extern void FUN_001cccc8(s32);

static inline void slot_zero(Slot *s) { lib_memset(s, 0, 0xB8); }

void FUN_001c2ba0(void)
{
    s32 i;
    s32 j;
    Slot *s;

    for (i = 0; i < 2; i++) {
        s = &D_006C2D60[i];
        slot_zero(s);
        s->f00 = -1;
        for (j = 0; j < 8; j++) {
            D_00575A38[i][j] = 0;
            D_00575A78[i][j] = 0;
        }
        s->f69 = 1;
        s->f50 = 11;
        s->f78 = 5;
        s->f4C = 0;
        s->f68 = 0;
        s->f54 = 0;
        s->f58 = 0;
        s->f5C = 1;
        s->f60 = 0;
        s->f18 = 0;
        s->f04 = 1;
        s->f05 = 1;
        s->f06 = 0;
        s->f07 = 0;
        s->f08 = 0;
        s->f6C = 0;
        s->f74 = 0;
        s->f10 = 1e9f;
        s->f0C = 1e9f;
        s->f48 = 1e9f;
        s->f44 = 1e9f;
        s->f84 = 1.0f;
    }
    if (D_003FABF0 == 1)
        FUN_001cccc8(1);
}
