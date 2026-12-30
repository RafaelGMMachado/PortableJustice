/* FUN_0029c728: construtor de efeito com animacao e matriz propria (base FUN_00188550). */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/target_mask.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Mat43 {
    V3 r[4];
} Mat43;

typedef struct VE {
    s16 delta;
    s16 index;
    void *fn;
} VE;

typedef struct Self {
    VE *vtbl;           /* 0x000 */
    char pad4[0x54];
    u8 f58;
    char pad59[0xF];
    u8 f68;
    char pad69[0x3F];
    u8 fA8;
    char padA9[0x3F];
    V3 vE8;             /* 0x0E8 */
    s32 fF4;
    s32 fF8;
    char padFC[8];
    Mat43 m;            /* 0x104 */
    s32 flags;          /* 0x134 */
    char anim[0x30];    /* 0x138 */
    char s168[0x18];    /* 0x168 */
    s16 f180;
    u8 f182;
    s32 f184;
    f32 f188;
} Self;

typedef void (*FloatFn)(void *, f32);

extern VE D_003BFBF8[];
extern u8 D_003F9898[];

extern void GameObject_construct_00188550(Self *, s32, V3 *, s32);
extern void *lib_memset(void *, s32, u32);
extern void StandardModel_construct_002bf378(void *);
extern void StandardExternalForce_construct_002b6ba8(void *);
extern s64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, s64);
extern void StandardModel_v3(void *, s32);
extern void StandardModel_v5(void *, s32);
#ifdef __mips__
extern void StandardModel_v7(void *, s32);
#else
extern void StandardModel_v7(void *, long long);
#endif
extern void FUN_00181ce8(Self *);

static inline void clear_mtx(Mat43 *m)
{
    lib_memset(m, 0, sizeof(Mat43));
}

Self *Prop_construct_0029c728(Self *self, BYREF_PARAM(V3, pos), s32 a, s32 b, TargetMask c, s32 flags, Mat43 *m)
{ BYREF_LOCAL(V3, pos)
    GameObject_construct_00188550(self, 0, &pos, 0);
    self->vtbl = D_003BFBF8;
    {
        V3 *v = &self->vE8;

        self->vE8.x = 0.0f;
        v->y = 0.0f;
        v->z = 0.0f;
    }
    self->fF4 = 0;
    self->fF8 = 0;
    clear_mtx(&self->m);
    self->flags = flags;
    StandardModel_construct_002bf378(self->anim);
    StandardExternalForce_construct_002b6ba8(self->s168);
    self->f182 = 0xF0;
    self->f188 = 1.0f;
    self->f180 = 0;
    self->f184 = 0;
    self->f58 = D_003F9898[0];
    self->f68 = D_003F9898[0];
    self->fA8 = D_003F9898[0];
    FUN_00188fd0(self, actor_get_flags(self) | 0x05808200);
    ((FloatFn)self->vtbl[6].fn)((char *)self + self->vtbl[6].delta, 4.0f);
    self->flags |= 1;
    self->m = *m;
    StandardModel_v3(self->anim, a);
    StandardModel_v5(self->anim, b);
    StandardModel_v7(self->anim, c);
    if (self->flags & 0x20) {
        FUN_00181ce8(self);
        FUN_00188fd0(self, actor_get_flags(self) | 0x4000000);
    }
    if (self->flags & 2)
        FUN_00188fd0(self, actor_get_flags(self) | 0x1000000);
    return self;
}
