#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct { f32 x, y, z; } V3;

typedef struct Obj {
    char *vtbl;             /* 0x00 */
    char pad4[4];
    f32 f8;                 /* 0x08 */
    f32 fC;                 /* 0x0C */
    s8 f10;                 /* 0x10 */
    s8 f11;                 /* 0x11 */
    char pad12[6];
    f32 f18;                /* 0x18 */
    f32 f1C;                /* 0x1C */
    char pad20[0x38];
    s32 f58;                /* 0x58 */
    s32 f5C;                /* 0x5C */
    s32 f60;                /* 0x60 */
    s32 f64;                /* 0x64 */
    s32 f68;                /* 0x68 */
    s32 f6C;                /* 0x6C */
    s32 f70;                /* 0x70 */
} Obj;

extern char D_003C20E0[];
extern char D_003E5790[];
extern char D_003F9948[];
extern char D_003F9950[];
extern char D_003F9958[];

extern void GameObject_construct_00188550(Obj *self, char *name, V3 *pos, void *env);
extern void GameObject_v4(Obj *self, s32 kind);
extern f32 FUN_00185458(void *env, char *name, s32 i);
extern void FUN_002a7c68(Obj *self, s32 i);
extern s64 actor_get_flags(Obj *self);
extern void FUN_00188fd0(Obj *self, s64 flags);
extern void FUN_00181ce8(Obj *self);

static inline f32 fmax_(f32 a, f32 b)
{
    f32 r;

#if defined(__mips__)
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
#else
    r = a > b ? a : b;
#endif
    return r;
}

Obj *PlanerForceField_construct_002a7b08(Obj *self, void *env, BYREF_PARAM(V3, pos), s16 kind, s32 id)
{ BYREF_LOCAL(V3, pos)
    f32 v;
    f32 m;

    GameObject_construct_00188550(self, D_003E5790, &pos, env);
    self->vtbl = D_003C20E0;
    self->f64 = id;
    self->f58 = 0;
    self->f6C = 0;
    self->f70 = 0;
    self->f60 = 1;
    self->f68 = -1;
    GameObject_v4(self, kind);
    self->fC = FUN_00185458(env, D_003F9948, 0);
    self->f18 = FUN_00185458(env, D_003F9950, 0);
    v = FUN_00185458(env, D_003F9958, 0);
    m = fmax_(self->f18, v);
    self->f5C = 0;
    self->f10 = (s32)m;
    self->f8 = m;
    self->f1C = v;
    self->f11 = (s32)self->fC + 1;
    FUN_002a7c68(self, -1);
    FUN_00188fd0(self, actor_get_flags(self) | (((s64)0x8000 << 26) | 0x3000));
    FUN_00181ce8(self);
    return self;
}
