/* FUN_0020ef18: atualização por quadro da descarga elétrica das mãos: liga animação, som e luzes, solta as
 * faíscas das duas mãos e puxa os arcos entre elas, e encerra no fim do tempo. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003F8BA0, 4");
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Mat { f32 m[12]; } Mat;

typedef struct Owner {
    char *vt;
    char p4[0xA4];
    char pool[4];       /* 0x0A8 */
    char pAC[0x1B4];
    char **names;       /* 0x260 */
} Owner;

typedef struct Arc {
    char p0[4];
    u32 seed;           /* 0x04 */
    s32 level;          /* 0x08 */
    char pC[4];
    Owner *o;           /* 0x10 */
    char p14[8];
    s32 t0;             /* 0x1C */
    s32 t1;             /* 0x20 */
    char p24[8];
    char *vt;           /* 0x2C */
    s32 first;          /* 0x30 */
    V3 dir;             /* 0x34 */
    char p40[4];
    s32 sysA;           /* 0x44 */
    s32 sysB;           /* 0x48 */
    V3 handA;           /* 0x4C */
    V3 handB;           /* 0x58 */
    s32 tStart;         /* 0x64 */
    s32 snd;            /* 0x68 */
} Arc;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFV)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
/* Chamadas virtuais (vtable do g++ 2.95: s16 d, s16 i, funcao) */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline void *m_10(void *o) { VE *e = VENT(o, 0x10); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 o_yaw(void *o) { VE *e = VENT(o, 0x18); return ((PFI)e->f)((char *)o + e->d); }
static inline void *o_138(void *o) { VE *e = VENT(o, 0x138); return ((PFP)e->f)((char *)o + e->d); }

typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003F736C;
extern char *D_003F8BA0;
extern char D_006C5360[], D_006C53B8[], D_006C5410[], D_006C5468[];
extern char D_003DC200[], D_003DC250[], D_003DC268[];

extern void FUN_00210538(Arc *);
extern s32 FUN_00210658(Arc *);
extern void FUN_002108a8(Arc *);
extern void FUN_0017e2c0(void *, BYREF(V3), s32, void *, s32, V3 *, V3 *, f32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern void FUN_001a36b8(s32);
extern void FUN_001a4038(s32);
extern s32 FUN_0018ac88(void);
extern void FUN_0018ad50(s32);
extern void FUN_0018ad88(s32);
extern void FUN_0018adc8(s32, Mat *);
extern void FUN_0018ae58(s32);
extern void *lib_memset(void *, s32, u32);
extern void FUN_00143018(Mat *, V3 *, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);
extern void debug_print(s32, char *, ...);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }
static inline void v3_add(V3 *v, V3 *o) { v->x += o->x; v->y += o->y; v->z += o->z; }
static inline void v3_add3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub3(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline s32 irand(Arc *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

static inline f32 frand(Arc *r) { return irand(r) * (1.0f / 65536.0f); }

/* Ponto sorteado dentro da esfera de raio 1. */
static inline void sphere(V3 *out, V3 *v, Arc *r)
{
    v3_set(v, 0.0f, 0.0f, 0.0f);
    do {
        v->x = 2.0f * frand(r) - 1.0f;
        v->y = 2.0f * frand(r) - 1.0f;
        v->z = 2.0f * frand(r) - 1.0f;
    } while (1.0f < v->x * v->x + v->y * v->y + v->z * v->z);
    *out = *v;
}

static inline s32 level_of(s32 l)
{
    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

static inline void mat_zero(Mat *m) { lib_memset(m, 0, sizeof(Mat)); }

/* Posição de um osso do dono. Macro: como inline, os endereços da pilha e o 1.0f são refeitos a cada chamada. */
#define bone(self, id, out, t)                                                                   \
    {                                                                                            \
        void *m = m_10(o_138((self)->o));                                                        \
                                                                                                 \
        *(t) = *o_pos((self)->o);                                                                \
        FUN_0017e2c0(m, BYREF_ARG(*(t)), o_yaw((self)->o), (self)->o->pool, id, out, 0, 1.0f);              \
    }

/* Variáveis locais: no original os blocos dividem os mesmos espaços da pilha (sp+0x40 a sp+0x16F). */
typedef union V3S { V3 v; s32 pad[4]; } V3S;
typedef union Frame {
    V3S v[19];
    struct { char p[0x10]; Mat m; } b;
    struct { char p[0x20]; Mat m; } c;
} Frame;
#define T(off) u.v[((off) - 0x40) / 16].v

void SpellFlyingCharge_v4(Arc *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    V3 a;
    V3 b;
    V3 c;
    Frame u;
    s32 n = level_of(self->level) - 1;
    s32 start = self->tStart;
    s32 wait = self->t0 + 30;

    FUN_00210538(self);
    if (D_003F736C < start) {
        v3_set(&a, 0.0f, 0.0f, 0.0f);
        v3_set(&b, 0.0f, 0.0f, 0.0f);
        bone(self, 2, &b, &c);
        particle_add(D_006C5360, &b, &a, 0.0f);
        v3_set(&c, 0.0f, 0.0f, 0.0f);
        bone(self, 3, &c, &T(0x40));
        particle_add(D_006C5360, &c, &a, 0.0f);
        self->handA = b;
        self->handB = c;
    }
    if (wait < D_003F736C)
        FUN_002108a8(self);
    if (D_003F736C == self->tStart) {
        char *name = D_003DC250;
        void *r = lump_get_entry(self->o->names[0], name, 1);

        if (!r) {
            debug_print(0x800, D_003DC200, name);
            return;
        }
        FUN_00106a88(0.05f, self->o->pool, r, 0x803);
        self->snd = FUN_001a43f8(lump_get_entry(self->o->names[0], D_003F8BA0, 1), self->o, 1.0f);
        FUN_001a36b8(self->snd);
        if (self->first) {
            self->sysA = FUN_0018ac88();
            self->sysB = FUN_0018ac88();
            self->first = 0;
        }
    }
    if (start < D_003F736C && self->t1 > D_003F736C) {
        if (FUN_00210658(self)) {
            s32 i;
            f32 k, q, f;

            v3_set(&a, 0.0f, 0.0f, 0.0f);
            v3_set(&b, 0.0f, 0.0f, 0.0f);
            v3_set(&c, 0.0f, 0.0f, 0.0f);
            bone(self, 0, &a, &T(0x50));
            bone(self, 1, &b, &T(0x50));
            FUN_0018ad50(self->sysA);
            for (i = 0; i < n + 1; i++) {
                mat_zero(&u.c.m);
                FUN_00143018(&u.c.m, &a, o_yaw(self->o));
                FUN_0018adc8(self->sysA, &u.c.m);
                sphere(&T(0x90), &T(0xA0), self);
                v3_mul(&T(0x50), &T(0x90), 3.0f);
                sphere(&T(0x90), &T(0xB0), self);
                particle_add(D_006C53B8, &c, &c, 0.0f);
                particle_add(D_006C5468, &T(0x90), &T(0x50), 0.0f);
            }
            FUN_0018ad88(self->sysA);
            FUN_0018ad50(self->sysB);
            {
                s32 j;

                for (j = 0; j < n + 1; j++) {
                    mat_zero(&u.b.m);
                    FUN_00143018(&u.b.m, &b, o_yaw(self->o));
                    FUN_0018adc8(self->sysB, &u.b.m);
                    particle_add(D_006C53B8, &c, &c, 0.0f);
                    sphere(&T(0x90), &T(0xA0), self);
                    v3_mul(&T(0x80), &T(0x90), 3.0f);
                    sphere(&T(0x90), &T(0xA0), self);
                    particle_add(D_006C5468, &T(0x90), &T(0x80), 0.0f);
                }
            }
            FUN_0018ad88(self->sysB);

            v3_set(&T(0x50), 0.0f, 0.0f, 0.0f);
            T(0x50).x = FUN_00142c98(o_yaw(self->o));
            T(0x50).y = FUN_00142d50(o_yaw(self->o));
            T(0x60) = self->dir;
            T(0x70) = self->dir;
            v3_set(&T(0x80), 0.0f, 0.0f, 0.0f);
            v3_set(&T(0x90), 0.0f, 0.0f, 0.0f);
            bone(self, 2, &T(0x80), &T(0xA0));
            bone(self, 3, &T(0x90), &T(0xA0));
            v3_sub3(&T(0xE0), &T(0x90), &T(0x80));
            v3_norm(&T(0xD0), &T(0xE0));
            v3_mul(&T(0xC0), &T(0xD0), 5.0f);
            v3_add3(&T(0xA0), &T(0x80), &T(0xC0));
            v3_set(&T(0xC0), 0.0f, 0.0f, 0.0f);
            v3_set(&T(0xD0), 0.0f, 0.0f, 0.0f);
            v3_sub3(&T(0x100), &T(0x80), &T(0xA0));
            v3_norm(&T(0xF0), &T(0x100));
            T(0xC0) = T(0xF0);
            v3_sub3(&T(0x110), &T(0x90), &T(0xA0));
            v3_norm(&T(0xF0), &T(0x110));
            T(0xD0) = T(0xF0);
            {
                s32 len = self->t1 - self->t0;

                f = 1.0f - (f32)(D_003F736C - self->t0) / (f32)len;
            }
            T(0x100) = T(0xC0);
            v3_mul(&T(0xF0), &T(0x100), f * 12.0f);
            v3_add(&T(0x80), &T(0xF0));
            T(0x100) = T(0xD0);
            v3_mul(&T(0xF0), &T(0x100), f * -12.0f);
            v3_add(&T(0x90), &T(0xF0));
            v3_set(&T(0xF0), 0.0f, 0.0f, 0.0f);
            v3_set(&T(0x100), 0.0f, 0.0f, 0.0f);
            bone(self, 17, &T(0x100), &T(0x120));
            bone(self, 16, &T(0xF0), &T(0x120));
            for (k = 1.0f; k < 5.0f; k += 1.0f) {
                f32 s = k / 5.0f;

                v3_sub3(&T(0x150), &T(0x80), &self->handA);
                v3_norm(&T(0x140), &T(0x150));
                v3_mul(&T(0x130), &T(0x140), s);
                v3_add3(&T(0x120), &self->handA, &T(0x130));
                particle_add(D_006C5360, &T(0x120), &T(0x70), 0.0f);
                particle_add(D_006C5410, &T(0xA0), &T(0x60), 0.0f);
            }
            particle_add(D_006C5360, &T(0x80), &T(0x60), 0.0f);
            particle_add(D_006C5360, &T(0xA0), &T(0x60), 0.0f);
            for (q = 1.0f; q < 5.0f; q += 1.0f) {
                f32 s = q / 5.0f;

                v3_sub3(&T(0x160), &T(0x90), &self->handB);
                v3_norm(&T(0x140), &T(0x160));
                v3_mul(&T(0x130), &T(0x140), s);
                v3_add3(&T(0x120), &self->handB, &T(0x130));
                particle_add(D_006C5360, &T(0x120), &T(0x70), 0.0f);
            }
            particle_add(D_006C5360, &T(0x90), &T(0x60), 0.0f);
            self->handA = T(0x80);
            self->handB = T(0x90);
        } else {
            self->t1 = D_003F736C;
        }
    }
    if (self->t1 <= D_003F736C) {
        char *name;
        void *r;

        FUN_0018ae58(self->sysA);
        FUN_0018ae58(self->sysB);
        name = D_003DC268;
        r = lump_get_entry(self->o->names[0], name, 1);
        if (!r) {
            debug_print(0x800, D_003DC200, name);
            return;
        }
        FUN_00106a88(1.0f, self->o->pool, r, 0x802);
        FUN_001a4038(self->snd);
        {
            VE *e = (VE *)(self->vt + 0x10);

            ((PFV)e->f)((char *)self + e->d);
        }
    }
}
