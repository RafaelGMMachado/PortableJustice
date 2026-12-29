#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed short s16; typedef signed int s32; typedef unsigned int u32; typedef float f32;
typedef int s64 __attribute__((mode(DI)));

typedef struct { f32 x, y, z; } V3;
typedef struct Obj {
    void *vt;
    char pad4[0x54];
    s32 f58;
} Obj;

extern char D_003C0048[];
extern char D_003F99C0[];

void GameObject_construct_00188550(Obj *, s32, V3 *, void *);
void GameObject_v4(Obj *, s32);
f32 FUN_00185458(void *, char *, s32);
void GameObject_v6(Obj *, f32);
void FUN_00181ce8(Obj *);
void FUN_00188fd0(Obj *, s64);

static inline f32 fmax_(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}

Obj *PoisonChamber_construct(Obj *self, BYREF_PARAM(V3, pos), s32 a2, void *a3, s16 t0)
{ BYREF_LOCAL(V3, pos)
    GameObject_construct_00188550(self, a2, &pos, a3);
    self->vt = D_003C0048;
    GameObject_v4(self, t0);
    GameObject_v6(self, fmax_(12.0f, FUN_00185458(a3, D_003F99C0, 0)));
    FUN_00181ce8(self);
    FUN_00188fd0(self, (s64)0xA000220200ULL);
    self->f58 = 1;
    return self;
}
