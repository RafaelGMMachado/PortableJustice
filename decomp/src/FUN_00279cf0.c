#include "../include/function_names.h"
typedef short s16; typedef int s32; typedef float f32;
typedef struct VtE { s16 d; s16 pad; void *(*fn)(void *); } VtE;
struct O { VtE *vt; char pad4[0x8C]; s32 f90; char pad94[0x18]; f32 fAC; f32 fB0; f32 fB4; };
extern char D_004D5838[]; extern char D_006C7A08[];
void particle_add(void *, void *, void *, f32);

void FUN_00279cf0(struct O *o) {
    if (o->f90) {
        void *g = D_006C7A08;
        f32 x = o->fAC;
        f32 y = o->fB0;
        VtE *e = &o->vt[1];
        o->fB4 += -8.333333f;
        o->fAC = x + x * -4.0f * 0.016666668f;
        o->fB0 = y + y * -4.0f * 0.016666668f;
        particle_add(g, e->fn((char *)o + e->d), D_004D5838, 0.0f);
    }
}
