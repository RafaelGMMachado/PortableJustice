#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 delta; s16 index; void *fn; } VE;
typedef struct Sprite { char *vt; char pad4[0x2C]; } Sprite;

typedef struct Self {
    char *vt;           /* 0x0 */
    s16 id;             /* 0x4 */
    char pad6[0x32];
    V3 pos;             /* 0x38 */
    char pad44[0x14];
    u8 x58;             /* 0x58 */
    char pad59[0xF];
    u8 x68;             /* 0x68 */
    char pad69[0x3F];
    u8 xA8;             /* 0xA8 */
    char padA9[0x3F];
    V3 center;          /* 0xE8 */
    f32 xF4;            /* 0xF4 */
    f32 xF8;            /* 0xF8 */
    f32 xFC;            /* 0xFC */
    s16 x100;           /* 0x100 */
    char pad102[2];
    char x104[0x30];    /* 0x104 */
    s32 x134;           /* 0x134 */
    Sprite sprite;      /* 0x138 */
    char x168[0x18];    /* 0x168 */
    s16 x180;           /* 0x180 */
    u8 x182;            /* 0x182 */
    s32 x184;           /* 0x184 */
    f32 x188;           /* 0x188 */
} Self;

extern char D_003BFBF8[];
extern u8 D_003F9898[];

extern void GameObject_construct_00188550(Self *, s32, V3 *, s32);
extern void *lib_memset(void *, s32, u32);
extern void StandardModel_construct_002bf378(Sprite *);
extern void StandardExternalForce_construct_002b6ba8(void *);
extern void StandardModel_v3(Sprite *, s32);
extern void StandardModel_v5(Sprite *, s32);
#ifdef __mips__
extern void StandardModel_v7(Sprite *, s32);
#else
extern void StandardModel_v7(Sprite *, long long);
#endif
extern s32 FUN_00188c60(Self *);
#ifdef __mips__
extern void FUN_0017d850(s32, s32, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
#else
extern void FUN_0017d850(s32, long long, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
#endif
extern void GameObject_v2(Self *, V3 *);
extern void FUN_0029c960(Self *, s32);
extern void FUN_0029cf68(Self *, s32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void set2(Self *s, f32 a, f32 b)
{
    s->xF4 = a;
    s->xF8 = b;
}

static inline void v3_add(V3 *d, const V3 *a, const V3 *b)
{
    v3_set(d, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline s32 vget(Sprite *s, s32 off)
{
    VE *e = (VE *)(s->vt + off);
    return ((s32 (*)(void *))e->fn)((char *)s + e->delta);
}

/* Construtor. Nomes são hipóteses. */
Self *Prop_construct_0029c218(Self *self, V3 *pos, s32 a, s32 b, TargetMask c, s32 flags)
{
    V3 p = *pos;
    s32 x0, y0, z0, x1, y1, z1;

    GameObject_construct_00188550(self, 0, &p, 0);
    self->vt = D_003BFBF8;
    v3_set(&self->center, 0.0f, 0.0f, 0.0f);
    self->xF4 = 0.0f;
    self->xF8 = 0.0f;
    lib_memset(self->x104, 0, 0x30);
    self->x134 = 0;
    StandardModel_construct_002bf378(&self->sprite);
    StandardExternalForce_construct_002b6ba8(self->x168);
    self->x182 = 0xF0;
    self->x188 = 1.0f;
    self->x180 = 0;
    self->x184 = 0;
    self->x58 = D_003F9898[0];
    self->x68 = D_003F9898[0];
    self->xA8 = D_003F9898[0];
    StandardModel_v3(&self->sprite, a);
    StandardModel_v5(&self->sprite, b);
    StandardModel_v7(&self->sprite, c);
    self->id = FUN_00188c60(self);
    self->xF4 = self->xF8 = 0.0f;
    self->x100 = 0;
    {
        s32 w = vget(&self->sprite, 0x10);

        FUN_0017d850(w, vget(&self->sprite, 0x30), &x0, &y0, &z0, &x1, &y1, &z1);
    }
    {
        f32 base = (f32)z0;
        self->center.z = (f32)((z0 + z1) >> 1);
        self->xFC = self->center.z - base;
        self->center.x = (f32)((x0 + x1) >> 1);
        self->center.y = (f32)((y0 + y1) >> 1);
    }
    if (flags & 4) {
        V3 sum;

        V3 *pp = &self->pos;

        v3_add(&sum, pp, &self->center);
        GameObject_v2(self, &sum);
    }
    FUN_0029c960(self, flags);
    FUN_0029cf68(self, flags);
    return self;
}
