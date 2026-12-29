#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Self {
    char pad[0x14];
    s32 mode;
} Self;

extern char D_004D5838[];
extern char D_006C7DC0[];
extern void FUN_001552e0(V3 *, f32, s32, s32, void *, void *);

void GorilliaShockRifleEffect_v5(Self *self, V3 *pos) {
    V3 t;

    if (self->mode == 1) {
        t = *pos;
        FUN_001552e0(&t, 4.5f, 15, 30, D_006C7DC0, D_004D5838);
        return;
    }
    t = *pos;
    FUN_001552e0(&t, 3.5f, 12, 26, D_006C7DC0, D_004D5838);
}
