/* FUN_00240bc8: solta 40 partículas num leque à frente do dono; a velocidade é um ponto sorteado
 * no plano lateral, normalizado, mais o avanço na direção do dono. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Info {
    char p00[0x48];
    u8 kind;                /* 0x48 */
} Info;

typedef struct Stats {
    char p000[0x308];
    Info info;              /* 0x308 */
} Stats;

typedef struct Owner {
    char p0[4];
    s16 angle;              /* 0x04 */
} Owner;

typedef struct Self {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Stats *st;              /* 0x0C */
    Owner *o;               /* 0x10 */
} Self;

extern s32 D_003F7F60;
extern s32 D_003A9DE8[];
extern char D_003F8978[];
extern char D_006C69B0[];
extern char D_006C6958[];

extern V3 FUN_001894d0(void *, s32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern s32 lib_fixunssfsi(f32);
extern void particle_add(char *, V3 *, V3 *, f32);

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
    return r;
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void v3_add(V3 *v, V3 *o)
{
    v->x += o->x;
    v->y += o->y;
    v->z += o->z;
}

static inline void v3_mul(V3 *r, V3 *a, f32 s)
{
    v3_set(r, a->x * s, a->y * s, a->z * s);
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline void v3_norm(V3 *out, V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v3_scale(v, s);
    *out = *v;
}

static inline f32 frand(Self *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return (s32)(r->seed >> 16) * (1.0f / 65536.0f);
}

/* Nível do poder: o global de teste vale só de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 n = D_003F7F60;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

static inline f32 stat(Self *self, void *tbl)
{
    Info *info = &self->st->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

void FUN_00240bc8(Self *self)
{
    V3 pos;
    V3 side;
    V3 dir;
    V3 v;
    V3 t40;
    V3 t50;
    f32 range;
    s32 i;
    V3 *p;

    pos = FUN_001894d0(self->o, 8);
    {
        Owner *o = self->o;

        v3_set(&side, FUN_00142d50(o->angle), -FUN_00142c98(o->angle), 0.0f);
    }
    {
        Owner *o = self->o;

        v3_set(&dir, FUN_00142c98(o->angle), FUN_00142d50(o->angle), 0.0f);
    }
    range = stat(self, D_003F8978) * 12.0f;
    range = fmin_s(240.0f, range);
    for (i = 0; i < 40; i++) {
        f32 r;

        t40 = side;
        r = 2.0f * frand(self) - 1.0f;
        v3_set(&v, t40.x * r, t40.y * r, 2.0f * frand(self) - 1.0f);
        v3_norm(&t40, &v);
        p = &v;             /* o ponteiro faz o sp+0x30 ficar em s0 para as duas emissões */
        v3_scale(&v, 30.0f);
        t50 = dir;
        v3_mul(&t40, &t50, fmax_s(range - 50.0f, 100.0f));
        v3_add(&v, &t40);
        if (i & 1)
            particle_add(D_006C69B0, &pos, p, 0.0f);
        particle_add(D_006C6958, &pos, p, 0.0f);
    }
}
