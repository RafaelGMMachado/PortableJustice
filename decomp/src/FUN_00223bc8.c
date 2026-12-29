/* FUN_00223bc8: carga do SpellPolymorph: particulas em volta das duas maos, luz entre elas e, no fim do
   prazo, o disparo (FUN_002248f0) com a mudanca de estado. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

typedef struct Owner {
    char *vt;               /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA8 - 6];
    char pool[0x260 - 0xA8];/* 0x0A8 */
    void **names;           /* 0x260 */
} Owner;

typedef struct Power { char name[0x48]; u8 character; } Power;

typedef struct Def {
    char p000[0x308];
    Power info;             /* 0x308 */
} Def;

/* luz ligada na grade do cenario */
typedef struct Light {
    struct Light *next;     /* 0x00 */
    struct Light *prev;     /* 0x04 */
    u8 b8, b9;              /* 0x08 */
    s16 r0, g0, b0, a0;     /* 0x0A */
    s16 r1, g1, b1, a1;     /* 0x12 */
    char p1A[2];
    f32 rad0, inv0;         /* 0x1C */
    f32 rad1, inv1;         /* 0x24 */
    f32 f2C;                /* 0x2C */
    V3 pos;                 /* 0x30 */
} Light;

/* SpellPolymorph (nome do RTTI) */
typedef struct Spell {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *obj;             /* 0x10 */
    s32 f14;
    s32 state;              /* 0x18 */
    char p1C[0x2C - 0x1C];
    VE *vt;                 /* 0x2C */
    s32 phase;              /* 0x30: 0 carga, 1 onda */
    s32 time;               /* 0x34 */
    s32 end;                /* 0x38 */
    Light light;            /* 0x3C */
    f32 radius;             /* 0x78 */
    s32 hits;               /* 0x7C */
} Spell;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline void *m_10(void *o) { VE *e = VENT(o, 0x10); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }

static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 irand(Spell *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

static inline f32 frand(Spell *r) { return irand(r) * (1.0f / 65536.0f); }

/* Ponto sorteado dentro da esfera de raio 1. */
static inline void sphere(V3 *out, V3 *v, Spell *r)
{
    v3_set(v, 0.0f, 0.0f, 0.0f);
    do {
        v->x = 2.0f * frand(r) - 1.0f;
        v->y = 2.0f * frand(r) - 1.0f;
        v->z = 2.0f * frand(r) - 1.0f;
    } while (1.0f < v->x * v->x + v->y * v->y + v->z * v->z);
    *out = *v;
}

extern s32 D_003FAA5C;
extern s32 D_003FB408;
extern char D_006C5DA8[], D_006C5CF8[], D_006C5D50[], D_006C5CA0[];

extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void FUN_00155c80(BYREF(V3), f32, void *, void *, void *, s32);
extern void FUN_00173298(Light *);
extern void FUN_00173278(Light *);
extern void FUN_002248f0(Spell *);

static inline void light_radius(Light *l, f32 r)
{
    f32 k = 1.0f / (r * r);

    l->inv0 = k;
    l->inv1 = k;
    l->rad1 = r;
    l->rad0 = r;
}

static inline void light_move(Light *l, V3 *p)
{
    l->pos = *p;
    FUN_00173298(l);
}

void FUN_00223bc8(Spell *self)
{
    V3 a;
    V3 b;
    V3 t20;
    V3 t30;
    V3 t40;
    V3 t50;
    s32 i;

    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 0.0f, 0.0f);
    {
        void *m = m_10(o_138(self->obj));

        t20 = *o_pos(self->obj);
        FUN_0017e2c0(m, BYREF_ARG(t20), o_yaw(self->obj), self->obj->pool, 1, &a, 0, 1.0f);
    }
    {
        void *m = m_10(o_138(self->obj));

        t20 = *o_pos(self->obj);
        FUN_0017e2c0(m, BYREF_ARG(t20), o_yaw(self->obj), self->obj->pool, 0, &b, 0, 1.0f);
    }
    for (i = 0; i < 5; i++) {
        sphere(&t30, &t40, self);
        v3_mul(&t20, &t30, 1.0f);
        v3_add(&a, &a, &t20);
        sphere(&t30, &t50, self);
        v3_mul(&t20, &t30, 1.0f);
        v3_add(&b, &b, &t20);
        sphere(&t30, &t40, self);
        v3_mul(&t20, &t30, 10.0f);
        particle_add(D_006C5DA8, &a, &t20, 0.0f);
        particle_add(D_006C5DA8, &b, &t20, 0.0f);
        face_sprite_add(BYREF_ARG(a), 5.0f, 10000.0f, 120, 120, 50, 8, D_003FAA5C, 0, 2);
        face_sprite_add(BYREF_ARG(b), 5.0f, 10000.0f, 120, 120, 50, 8, D_003FAA5C, 0, 2);
    }
    v3_sub(&t30, &b, &a);
    v3_add(&t20, &a, &t30);
    light_move(&self->light, &t20);
    light_radius(&self->light, (f32)self->time / (f32)self->end * 60.0f + 60.0f);
    if (self->time > D_003FB408) {
        FUN_00155c80(BYREF_ARG(a), 4.0f, D_006C5CF8, D_006C5D50, D_006C5CA0, 0);
        FUN_00173278(&self->light);
        FUN_002248f0(self);
        self->time = 0;
        self->phase = 1;
        self->state = 0;
        ((void (*)(void *))self->vt[6].f)((char *)self + self->vt[6].d);
    }
}
