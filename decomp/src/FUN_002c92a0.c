#include "../include/function_names.h"
#include "../include/common.h"

/* FUN_002c92a0: atualiza a aura: anel de partículas, dois rastros girando e a descida do alvo. */

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEntry { s16 d; s16 i; void *f; } VEntry;
typedef struct Obj { VEntry *vt; } Obj;

typedef struct Self {
    char p0[0x4C4];
    void *rastroA;      /* 0x4C4 */
    void *rastroB;      /* 0x4C8 */
    f32 raio;           /* 0x4CC */
    s32 ang;            /* 0x4D0 */
    char p4D4[0x14];
    Obj *alvo;          /* 0x4E8 */
    char p4EC[0x138];
    s32 descendo;       /* 0x624 */
} Self;

typedef struct { u32 v; } Seed;
extern Seed D_003F7278;
extern char D_006CB618[];
extern V3 D_004D5838;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_00188c88(Self *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 FUN_0018e238(void *);
extern void *FUN_0018de00(s32, s32, f32, s32, s32, s32, s32, s32);
extern void FUN_0018e058(void *, V3 *, V3 *, f32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);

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

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline s32 sorteia(s32 n)
{
    D_003F7278.v = D_003F7278.v * 0x19660D + 0x3C6EF35F;
    return (s32)(D_003F7278.v >> 16) % n;
}

static inline void direcao(V3 *v, s32 ang)
{
    f32 c = FUN_00142c98(ang);
    f32 s = FUN_00142d50(ang);

    v3_set(v, c, s, 0.0f);
}

static inline V3 *posicao(Obj *o)
{
    VEntry *e = &o->vt[1];

    return ((V3 *(*)(void *))e->f)((char *)o + e->d);
}

static inline void reposiciona(Obj *o, V3 *p)
{
    VEntry *e = &o->vt[2];

    ((void (*)(void *, V3 *))e->f)((char *)o + e->d, p);
}

void FUN_002c92a0(Self *self)
{
    V3 p;
    V3 v;
    V3 a;
    V3 t;
    V3 b;
    s32 i;

    if (self->raio > 0.0f) {
        v3_set(&p, 0.0f, 1495.0f, self->raio);
        if (self->raio > 10.0f) {
            for (i = 0; i < 150; i++) {
                direcao(&v, sorteia(0x7FFE));
                v3_mul(&t, &v, 415.0f);
                v3_sub(&a, &p, &t);
                a.z -= FUN_00188c88(self) * 450.0f;
                particle_add(D_006CB618, &a, &D_004D5838, 0.0f);
            }
        }
        if (!FUN_0018e238(self->rastroA)) {
            self->rastroA = FUN_0018de00(3, 1000, 1.0f, 2, 150, 50, 200, 128);
        }
        if (!FUN_0018e238(self->rastroB)) {
            self->rastroB = FUN_0018de00(3, 1000, 1.0f, 2, 150, 50, 200, 128);
        }
        self->ang += 0x2EE;
        if (self->ang > 0xFFFE) {
            self->ang = 0;
        }
        if (self->descendo) {
            self->raio -= 2.0833335f;
            if (self->raio > 10.0f) {
                v = *posicao(self->alvo);
                v.z -= 2.0833335f;
                reposiciona(self->alvo, &v);
            }
            if (self->raio < 10.0f) {
                self->raio = 10.0f;
                self->descendo = 0;
                FUN_00188fd0(self->alvo, actor_get_flags(self->alvo) | 0x200);
            }
        }
        {
            V3 u;
            V3 w;
            V3 w2;

            {
                f32 c = FUN_00142c98(self->ang);
                f32 sn = FUN_00142d50(self->ang);

                v3_set(&v, c, sn, 0.0f);
            }
            v3_mul(&u, &v, 415.0f);
            v3_sub(&a, &p, &u);
            v3_mul(&u, &v, 415.0f);
            v3_sub(&b, &p, &u);
            b.z = 0.0f;
            FUN_0018e058(self->rastroA, &a, &b, 0.1f);

            v3_mul(&w, &v, -415.0f);
            v3_sub(&u, &p, &w);
            a = u;
            v3_mul(&w2, &v, -415.0f);
            v3_sub(&u, &p, &w2);
            a.z = self->raio;
            b = u;
            b.z = 0.0f;
            FUN_0018e058(self->rastroB, &a, &b, 0.1f);
        }
    }
}
