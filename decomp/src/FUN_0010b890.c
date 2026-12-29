/* FUN_0010b890: segue um ponto (valor s16 em +0x6E) com amortecimento, usando a direcao
 * do mundo e a distancia ao alvo. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Obj {
    char p0[0x48];
    s32 f48;
    char p4C[4];
    s32 i50;
    s32 i54;
    char p58[0xE];
    s16 h66;
    s16 tab[3];     /* 0x68 */
    s16 h6E;
    char p70[0x10];
    f32 f80;
    char p84[4];
    f32 f88;
    f32 f8C;
    char p90[0x34];
    f32 fC4;
    char pC8[4];
    f32 fCC[3];
    f32 fD8[3];
    char pE4[0xC];
    s8 fF0;
    char pF1[0x33];
    f32 f124;
} Obj;

extern char D_003F6E00[];
extern f32 D_006BC800[];
extern V3 D_006BC8F0;

extern void effect_place_with_shake(Obj *, V3 *, f32, f32, f32);
extern void FUN_00109db8(Obj *, s32);
extern s32 FUN_0010a5f0(Obj *);
extern s32 lib_fixunssfsi(f32);
extern f32 FUN_00166b68(f32, V3 *, V3 *, char *);

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}
static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;
#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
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
static inline f32 invsqrt(f32 x)
{
    u32 bits = *(u32 *)&x;
    s32 k = lib_fixunssfsi((f32)bits * -0.5f + 1.5973587e9f);

    return *(f32 *)&k;
}
static inline V3 v3_normalize(V3 *v)
{
    f32 s = invsqrt(v->x * v->x + v->y * v->y + v->z);

    v3_scale(v, s);
    return *v;
}
static inline s32 *imin(s32 *a, s32 *b)
{
    return *b < *a ? b : a;
}
static inline f32 fabs_(f32 x)
{
    f32 r;
    r = __builtin_fabsf(x);
    return r;
}

void FUN_0010b890(Obj *self)
{
    V3 dir;
    V3 t;
    f32 r, m, k, f3;
    s32 d;
    s32 a3, a2, sum, c;
    s16 s0;

    effect_place_with_shake(self, 0, D_006BC8F0.x, D_006BC8F0.y, D_006BC8F0.z);
    v3_set(&dir, D_006BC800[2], D_006BC800[5], 0.0f);
    if (fabs_(dir.x) > 0.0001f || fabs_(dir.y) > 0.0001f)
        t = v3_normalize(&dir);
    v3_set(&t, 0.0f, 0.0f, 0.0f);
    r = FUN_00166b68(120.0f, &D_006BC8F0, &t, D_003F6E00);
    m = fmax_s(0.0f, -(t.x * dir.x + t.y * dir.y + t.z * dir.z));
    f3 = fmin_s(1.0f, 1.0f - m + 0.5f);
    if (r >= 0.0f && r <= 1.0f)
        self->f124 = 1.0f - r;
    else
        self->f124 = 0.0f;
    self->f124 = self->f124 * f3;
    if (self->f8C != 0.0f)
        a3 = (s32)((f32)self->tab[self->i54] + (f32)(self->tab[self->i50] - self->tab[self->i54]) * self->f80);
    else
        a3 = self->tab[self->i50];
    c = 0x3FFF;
    sum = a3 + (s16)(s32)(self->f124 * (f32)(0x43E7 - a3));
    s0 = (s16)*imin(&c, &sum);
    a2 = FUN_0010a5f0(self);
    if (s0 < self->h6E)
        s0 = (s16)(s32)((f32)(self->h6E + s0) * 0.5f + 0.5f);
    d = s0 - a2;
    if (self->f48 != 0) {
        self->f88 = 0.0f;
        a2 = s0;
    } else {
        f32 f = (self->f88 + (f32)d * 0.5f) * 0.5f;

        self->f88 = f;
        if (self->fF0 != 0)
            self->f88 = f * (1.0f - self->fC4 * self->fC4 * self->fC4);
        k = self->f124 * 10.0f + 1.0f;
        self->f88 = fmin_s(self->fCC[self->i50] * k, self->f88);
        self->f88 = fmax_s(self->fD8[self->i50], self->f88);
    }
    if (self->f88 > 0.0f)
        self->f88 = fmin_s((16383.0f - (f32)a2) * 0.15f, self->f88);
    a2 = (s16)(a2 + (s32)self->f88);
    if ((a2 >= s0 && self->f88 >= 0.0f) || (a2 <= s0 && self->f88 <= 0.0f)) {
        self->f88 = 0.0f;
        a2 = s0;
    }
    self->h6E = a2;
    FUN_00109db8(self, a2);
}
