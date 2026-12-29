#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Obj {
    char *vtbl;       /* 0x00 */
    char p4[4];
    f32 f8;
    f32 fC;
    u8 f10;
    u8 f11;
    char p12[6];
    f32 f18;
    f32 f1C;
    char p20[0x38];
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
} Obj;

extern char D_003C20E0[];
extern char D_003E5790[];

extern Obj *GameObject_construct_00188550(Obj *, void *, V3 *, s32);
extern void GameObject_v4(Obj *, s16);
extern void FUN_002a7c68(Obj *, s32);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern void FUN_00181ce8(Obj *);

static inline f32 fmax_(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a > b ? a : b;
#endif
}

Obj *PlanerForceField_construct_002a79c8(Obj *self, s32 owner, BYREF_PARAM(V3, pos), s16 a3, s32 kind, s32 t1, f32 a, f32 b, f32 c)
{ BYREF_LOCAL(V3, pos)
    f32 m;

    GameObject_construct_00188550(self, D_003E5790, &pos, owner);
    self->vtbl = D_003C20E0;
    self->f58 = 0;
    self->f64 = t1;
    self->f6C = 0;
    self->f70 = 0;
    self->f60 = 1;
    self->f68 = -1;
    GameObject_v4(self, a3);
    self->fC = a;
    self->f18 = b;
    self->f1C = c;
    m = fmax_(b, c);
    self->f5C = 0;
    self->f10 = (s32)m;
    self->f8 = m;
    self->f11 = (s32)a + 1;
    FUN_002a7c68(self, kind);
    FUN_00188fd0(self, actor_get_flags(self) | (((s64)0x8000 << 0x1A) | 0x3000));
    FUN_00181ce8(self);
    return self;
}
