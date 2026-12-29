#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
/* FUN_002e5e70: construtor derivado de FUN_002c0190; monta um anel de 8 segmentos. */

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Trio { s32 a, b, c; } Trio;
typedef struct Handle { s32 p; } Handle;

typedef struct Seg {
    s32 pad0;
    V3 a;           /* 0x04 */
    V3 b;           /* 0x10 */
    char pad1C[0x18];
} Seg;              /* 0x34 */

typedef struct Self {
    char *vt;           /* 0x000 */
    char pad4[0x484];
    s32 i488;
    char pad48C[8];
    s32 i494, i498, i49C, i4A0, i4A4, i4A8, i4AC, i4B0, i4B4, i4B8, i4BC;
    s32 i4C0, i4C4, i4C8, i4CC;
    char pad4D0[8];
    s32 i4D8, i4DC, i4E0, i4E4, i4E8;
    char pad4EC[8];
    s32 i4F4;
    Trio t4F8;          /* 0x4F8 */
    Handle h504;        /* 0x504 */
    s32 i508, i50C;
    Trio t510;          /* 0x510 */
    Seg seg[8];         /* 0x51C */
    void *p6BC;         /* 0x6BC */
} Self;

extern char D_003C4A80[];
extern char D_003E82A8[];

extern void ScriptActor_construct(Self *, void *, BYREF(V3), s16, s32);
extern void handle_set(Handle *, void *);
extern void FUN_0039ae90(Seg *);
extern void FUN_00181ce8(Self *);
extern s64 actor_get_flags(Self *);
extern void FUN_00188fd0(Self *, s64);
extern u32 lib_fixunssfsi(f32);
extern void *FUN_002e6350(Self *);
extern s32 FUN_0013bc30(Self *, s32, s32, s32);
extern void FUN_0013a680(Self *);
extern void lump_get(char *);

static inline void trio_init(Trio *t)
{
    t->a = 0;
    t->b = 0;
    t->c = 0;
}

static inline void handle_init(Handle *h)
{
    h->p = 0;
    handle_set(h, 0);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline f32 rsqrtf(f32 sum)
{
    u32 bits = *(u32 *)&sum;
    f32 var = (f32)bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    return *(f32 *)&k;
}

static inline void vscale(V3 *v, f32 k)
{
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

static inline void normaliza(V3 *v)
{
    vscale(v, rsqrtf(v->x * v->x + v->y * v->y + v->z));
}

Self *boss_GorillaGrodd_construct(Self *self, void *p2C, BYREF_PARAM(V3, pos), s16 kind, s32 arg5)
{ BYREF_LOCAL(V3, pos)
    V3 v;
    V3 t;
    s32 i;
    Seg *s;

    ScriptActor_construct(self, p2C, BYREF_ARG(pos), kind, arg5);
    self->vt = D_003C4A80;
    self->i488 = 0;
    self->i494 = 0;
    self->i498 = 0;
    self->i49C = 0;
    self->i4A0 = 1;
    self->i4A4 = 0;
    self->i4A8 = 0;
    self->i4AC = 0;
    self->i4B0 = 0;
    self->i4B4 = 0;
    self->i4B8 = -1;
    self->i4BC = 0;
    self->i4C0 = 0;
    self->i4C4 = 0;
    self->i4C8 = 0;
    self->i4CC = 0;
    self->i4D8 = 0x1E;
    self->i4DC = 0;
    self->i4E0 = 0xFF;
    self->i4E4 = 0;
    self->i4E8 = 0xBB8;
    trio_init(&self->t4F8);
    handle_init(&self->h504);
    self->i508 = 0;
    self->i50C = 0;
    trio_init(&self->t510);
    s = self->seg;
    i = 7;
    do {
        FUN_0039ae90(s);
        s++;
        i--;
    } while (i != -1);
    FUN_00181ce8(self);
    FUN_00188fd0(self, actor_get_flags(self) | 0x1000);

    v3_set(&v, 1.0f, 1.0f, 0.0f);
    normaliza(&v);
    t = v;
    v3_set(&t, 1.0f, 0.0f, 0.0f);
    self->seg[0].a = t;
    self->seg[0].b = v;
    v3_set(&t, 0.0f, 1.0f, 0.0f);
    self->seg[1].a = self->seg[0].b;
    self->seg[1].b = t;
    self->seg[2].a = self->seg[1].b;
    self->seg[2].b = v;
    self->seg[2].b.x = -self->seg[2].b.x;
    v3_set(&t, -1.0f, 0.0f, 0.0f);
    self->seg[3].a = self->seg[2].b;
    self->seg[3].b = t;
    v3_set(&t, -v.x, -v.y, -v.z);
    self->seg[4].a = self->seg[3].b;
    self->seg[4].b = t;
    v3_set(&t, 0.0f, -1.0f, 0.0f);
    self->seg[5].a = self->seg[4].b;
    self->seg[5].b = t;
    self->seg[6].a = self->seg[5].b;
    self->seg[6].b = v;
    self->seg[6].b.y = -self->seg[6].b.y;
    self->seg[7].a = self->seg[6].b;
    self->seg[7].b = self->seg[0].a;
    self->i4F4 = 0;
    self->p6BC = FUN_002e6350(self);
    FUN_0013bc30(self, 0, 0, 1);
    FUN_0013a680(self);
    lump_get(D_003E82A8);
    return self;
}
