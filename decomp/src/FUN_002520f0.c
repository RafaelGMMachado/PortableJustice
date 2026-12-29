/* FUN_002520f0 (irmã de FUN_002038c0): efeito de carga da arma de feixe: luz pulsante no osso da mão e duas nuvens de partículas
 * que crescem com a carga. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Owner {
    char *vt;
    char p4[0xA4];
    char pool[4];       /* 0x0A8 */
} Owner;

typedef struct Charge {
    char p0[4];
    u32 seed;           /* 0x04 */
    s32 level;          /* 0x08 */
    char pC[4];
    Owner *o;           /* 0x10 */
    char p14[0x24];
    s32 pulse;          /* 0x38 */
    f32 amount;         /* 0x3C */
} Charge;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
/* Chamadas virtuais (vtable do g++ 2.95: s16 d, s16 i, funcao) */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline void *m_10(void *o) { VE *e = VENT(o, 0x10); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }
static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }

typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003FAC0C;
extern char D_006C7350[], D_006C72F8[];

extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
extern void face_sprite_add(BYREF(V3), f32, f32, s32, s32, s32, s32, s32, s16, s32);
extern void particle_add(char *, V3 *, V3 *, f32);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline s32 irand(Charge *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

static inline f32 frand(Charge *r) { return irand(r) * (1.0f / 65536.0f); }

/* Ponto sorteado dentro da esfera de raio 1. */
static inline void sphere(V3 *out, V3 *v, Charge *r)
{
    v3_set(v, 0.0f, 0.0f, 0.0f);
    do {
        v->x = 2.0f * frand(r) - 1.0f;
        v->y = 2.0f * frand(r) - 1.0f;
        v->z = 2.0f * frand(r) - 1.0f;
    } while (1.0f < v->x * v->x + v->y * v->y + v->z * v->z);
    *out = *v;
}

/* Nível da arma: o global de teste vale só de 1 a 5. */
static inline s32 level(Charge *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

static inline s32 iabs(s32 v) { return v < 0 ? -v : v; }

void FUN_002520f0(Charge *self, f32 amount)
{
    V3 org;
    V3 a;
    V3 b;
    V3 t30;
    V3 t40;
    V3 t50;
    s32 lv, i, n;

    v3_set(&org, 0.0f, 0.0f, 0.0f);
    self->amount = amount;
    lv = level(self);
    {
        void *m = m_10(o_138(self->o));

        a = *o_pos(self->o);
        FUN_0017e2c0(m, BYREF_ARG(a), o_yaw(self->o), self->o->pool, 1, &org, 0, 1.0f);
    }
    self->pulse++;
    if (self->pulse > 50)
        self->pulse = -self->pulse;
    face_sprite_add(BYREF_ARG(org), 10.0f, iabs(self->pulse) / 50.0f * 12024.0f + 0.0f, 128, 128, 128, 128, D_003FAC0C, 0, 2);
    for (i = 0; i < 7; i++) {
        sphere(&b, &t30, self);
        v3_mul(&a, &b, 3.0f);
        t50 = a;
        v3_mul(&t40, &t50, 7.0f);
        v3_sub3(&b, &org, &t40);
        particle_add(D_006C7350, &b, &a, 0.0f);
    }
    n = (lv * 10 + 20.0f) * amount + 0.5f;
    for (i = 0; i < n; i++) {
        V3 *o = &org;
        f32 k = amount * 10.0f;

        sphere(&t30, &t40, self);
        v3_mul(&b, &t30, k);
        v3_add3(&a, o, &b);
        sphere(&t30, &t40, self);
        v3_mul(&b, &t30, 5.0f);
        particle_add(D_006C72F8, &a, &b, 0.0f);
    }
}
