#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_00316ee8: update: avisa o dono, roda o estado atual e solta partículas. */

asm(".extern D_003F9E58, 4");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEntry { s16 d; s16 i; void *f; } VEntry;
typedef struct Obj { VEntry *vt; } Obj;
typedef struct Trio { s32 a, b, c; } Trio;

typedef struct Self {
    VEntry *vt;         /* 0x000 */
    char p4[0x120];
    s32 ativo;          /* 0x124 */
    s32 sorte;          /* 0x128 */
    s32 i12C;
    s32 tempo;          /* 0x130 */
    s32 estado;         /* 0x134 */
} Self;

typedef struct Msg {
    Self *dono;
    f32 f4;
    Trio t;             /* 0x08 */
    s16 h14;
    s32 i18;
} Msg;

extern u32 D_003F7278;
extern s32 D_003F9E58;
extern char D_006CE8A0[];

extern s64 actor_get_flags(Self *);
extern void FUN_00317c10(Self *);
extern void FUN_00317c48(Self *);
extern void FUN_00317da8(Self *);
extern void FUN_00318198(Self *);
extern void FUN_00317848(Self *);
extern void FUN_00317340(Self *);
extern void FUN_00317ae8(Self *);
extern s32 lib_fixunssfsi(f32);
extern f32 FUN_00188c88(Self *);
extern void FUN_00188d68(V3 *, Self *);
extern void particle_add(void *, V3 *, V3 *, f32);

static inline void trio_init(Trio *t)
{
    t->a = 0;
    t->b = 0;
    t->c = 0;
}

static inline void msg_init(Msg *m, Self *dono, f32 v)
{
    m->dono = dono;
    m->f4 = v;
    trio_init(&m->t);
    m->h14 = 0;
    m->i18 = 0;
}

static inline Obj *comp(Self *o)
{
    VEntry *e = &o->vt[36];

    return ((Obj *(*)(void *))e->f)((char *)o + e->d);
}

static inline Obj *sub(Obj *o)
{
    VEntry *e = &o->vt[8];

    return ((Obj *(*)(void *))e->f)((char *)o + e->d);
}

static inline void envia(Obj *o, f32 v, Msg *m)
{
    VEntry *e = &o->vt[2];

    ((void (*)(void *, Msg *, f32))e->f)((char *)o + e->d, m, v);
}

static inline V3 *posicao(Self *o)
{
    VEntry *e = &o->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
}

static inline f32 rsqrtf(f32 sum)
{
    u32 bits = *(u32 *)&sum;
    f32 var = (f32)bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    return *(f32 *)&k;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    v3_scale(v, rsqrtf(v->x * v->x + v->y * v->y + v->z * v->z));
    *out = *v;
}

static inline void v3_normk(V3 *out, V3 *v, f32 k)
{
    v3_scale(v, k);
    *out = *v;
}

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

static inline f32 rndf(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
}

static inline void v3_rand(V3 *v)
{
    v->x = 2.0f * rndf() - 1.0f;
    v->y = 2.0f * rndf() - 1.0f;
    v->z = 2.0f * rndf() - 1.0f;
}

static inline u32 rndn(u32 n)
{
    return rnd() % n;
}

void boss_DoomsdayCloner_v23(Self *self)
{
    Msg msg;
    s32 i;

    msg_init(&msg, self, 1.0f);
    envia(sub(comp(self)), 1.0f, &msg);
    if (actor_get_flags(self) & 0x800000) {
        self->tempo = 0;
        self->estado = 3;
        self->ativo = 0;
    }
    self->tempo++;
    switch (self->estado) {
    case 0:
        FUN_00317c10(self);
        break;
    case 1:
        FUN_00317c48(self);
        break;
    case 2:
        FUN_00317da8(self);
        break;
    case 3:
        FUN_00318198(self);
        break;
    }
    if (self->ativo != 0) {
        for (i = 0; i < D_003F9E58; i++) {
            V3 *pos = posicao(self);
            V3 a;
            V3 b;
            V3 v;
            V3 r;
            V3 alt;
            V3 *p = &r;

            v3_rand(&r);
            v3_normk(&v, p, rsqrtf(r.x * r.x + r.y * r.y + r.z * r.z));
            v3_mul(&b, &v, FUN_00188c88(self) * 2.5f * 12.0f);
            v3_add(&a, pos, &b);
            FUN_00188d68(&v, self);
            v3_set(&alt, 0.0f, 0.0f, FUN_00188c88(self));
            v3_add(&b, &v, &alt);
            particle_add(D_006CE8A0, &a, &b, 0.0f);
        }
        FUN_00317848(self);
        if ((s32)rndn(100) < 50) {
            FUN_00317340(self);
        }
        if (self->sorte != 0 && (s32)rndn(100) < 60) {
            FUN_00317ae8(self);
        }
    }
}
