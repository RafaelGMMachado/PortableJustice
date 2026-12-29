#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mat33 { f32 a[9]; V3 t; } Mat33;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Obj { VE *vt; char p4[0x114]; Mat33 m118; } Obj;
typedef struct Has { char p0[0xC]; void *f0C; } Has;

extern s32 FUN_0026ca18(void *);
extern void FUN_00259510(void *, void *);
extern void FUN_00141f40(Mat33 *, Mat33 *, V3 *);
extern void FUN_00141bf0(Mat33 *, s32, s16);
extern void FUN_00256c10(void *, void *, s32, s32);
extern void FUN_00271688(void *, void *, s32);

#define VC(T, o, n) ({ Obj *_o = (Obj *)(o); ((T (*)(void *))(*(VE **)_o)[n].fn)((char *)_o + (*(VE **)_o)[n].delta); })

static inline s32 has(Has *p)
{
    return p != 0 && p->f0C != 0;
}

void BreakableCar_v24(Obj *self)
{
    s32 h = FUN_0026ca18(self);
    void *o = VC(void *, self, 38);

    if (has(*VC(Has **, o, 6))) {
        FUN_00259510(self, (char *)self + 0x13C);
    } else {
        Mat33 *m = (Mat33 *)((char *)self + 0x13C);
        Mat33 *src = &self->m118;
        V3 v = *VC(V3 *, self, 1);
        FUN_00141f40(m, src, &v);
        FUN_00141bf0(m, 2, 0x4000);
    }
    VC(void, VC(void *, self, 42), 7);
    FUN_00256c10(self, (char *)self + 0x13C, 4, 4);
    FUN_00271688(self, (char *)self + 0x13C, h);
}
