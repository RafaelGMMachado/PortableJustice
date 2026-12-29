/* FUN_00210658 (SpellFlyingCharge): move o dono na direcao da investida; devolve 0 quando bate em algo.
   Nomes sao hipoteses. */
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0xC0];
    s32 f4A0;               /* 0x4A0 */
    char p4A4[0x30];
    s32 f4D4;               /* 0x4D4 */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct SpellFlyingCharge {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C */
    s32 t1;                 /* 0x20 */
    char p24[8];
    void *vt;               /* 0x2C */
    s32 first;              /* 0x30 */
    V3 dir;                 /* 0x34 */
    s16 f40;                /* 0x40 */
    s16 f42;                /* 0x42 */
    s32 sysA;               /* 0x44 */
    s32 sysB;               /* 0x48 */
    V3 handA;               /* 0x4C */
    V3 handB;               /* 0x58 */
    s32 tStart;             /* 0x64 */
    s32 snd;                /* 0x68 */
} SpellFlyingCharge;

#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
static inline V3 *o_pos(Actor *o) { VE *e = VENT(o, 0x8); return ((V3 *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 o_yaw(Actor *o) { VE *e = VENT(o, 0x18); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline Actor *o_138(Actor *o) { VE *e = VENT(o, 0x138); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
static inline void *m_10(Actor *o) { VE *e = VENT(o, 0x10); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_mul(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);

/* Posicao de um osso do dono (macro: como inline, os enderecos da pilha sao refeitos a cada chamada). */
#define bone(self, id, out, t)                                                                   \
    {                                                                                            \
        void *m = m_10(o_138((self)->o));                                                        \
                                                                                                 \
        *(t) = *o_pos((self)->o);                                                                \
        FUN_0017e2c0(m, BYREF_ARG(*(t)), o_yaw((self)->o), (self)->o->pool, id, out, 0, 1.0f);              \
    }

extern struct { s32 n; } D_003FABF4;

extern f32 FUN_00210fc8(SpellFlyingCharge *);
extern s32 FUN_001c5118(Actor *, V3 *, s32 *);
extern s32 FUN_00186828(Actor *, V3 *, s32, s32, s32, s32);

s32 FUN_00210658(SpellFlyingCharge *self)
{
    V3 mv;
    V3 a;
    V3 b;
    V3 c;
    V3 t;
    s32 hit;
    f32 k = FUN_00210fc8(self);

    b = self->dir;
    v3_mul(&a, &b, k);
    v3_mul(&mv, &a, 60.0f);
    if (D_003FABF4.n >= 2) {
        s32 mask = 0;

        FUN_001c5118(self->o, &mv, &mask);
    }
    hit = FUN_00186828(self->o, &mv, 0, 0, 0, 0);
    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&c, 0.0f, 0.0f, 0.0f);
    bone(self, 3, &a, &t);
    bone(self, 3, &c, &t);
    return (hit & 1) ^ 1;
}
