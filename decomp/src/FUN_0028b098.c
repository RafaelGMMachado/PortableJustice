#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;

extern char D_004D5838[];
extern char D_006C93C0[];
extern char D_006C9418[];
extern void FUN_001552e0(V3 *, f32, s32, s32, void *, void *);

void MachineGunEffect_v5(void *unused, V3 *pos) {
    V3 t;

    t = *pos;
    FUN_001552e0(&t, 3.5f, 10, 20, D_006C93C0, D_004D5838);
    t = *pos;
    FUN_001552e0(&t, 0.5f, 10, 10, D_006C9418, D_004D5838);
}
