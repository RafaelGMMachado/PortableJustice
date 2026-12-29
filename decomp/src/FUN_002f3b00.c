/* FUN_002f3b00: decisao de um inimigo: se o alvo esta perto e na mesma altura, ataca; senao escolhe uma de quatro
 * animacoes pela distancia, angulo ate o centro e sorteio. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct Self { char *vt; s16 ang; char p6[0x4A6]; s32 combo; s32 mode; char p4B4[0xC]; s32 f4C0; };
typedef struct Names { char *s[4]; } Names;

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))
typedef void *(*PFP)(void *);
static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))

extern f32 D_003FBD24, D_003FBD28, D_003FBD2C, D_003FBD30;
typedef struct Rnd { u32 s; } Rnd;
extern Rnd D_003F7278;
extern V3 D_006CCA70;
extern Names D_003E8CB0;
extern char D_003E8C48[], D_003E8C58[];

extern f32 FUN_002ca258(void *);
extern void *FUN_002ca6c8(void *);
extern void FUN_002f41e0(void *);
extern s32 FUN_002cb490(void *);
extern void FUN_002cae10(void *, char *);
extern s32 FUN_002cb710(f32);
extern u32 FUN_00188c60(void *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern s32 lib_fixunssfsi(f32);
extern f32 sqrtf(f32);
extern f32 fabsf(f32);
#ifdef __mips__
extern void FUN_00122e68(void *, s32, s32, s32, s32, f32, s32, s32, s32, f32, f32, s32);
#define CHAMA FUN_00122e68(self, 15, 6, 4, 250, 0.1f, 200, 100, 0, 0.3f, 0.0f, 50); FUN_00122e68(self, 15, 7, 5, 250, 0.1f, 200, 100, 0, 0.3f, 0.0f, 50);
#else
extern void FUN_00122e68(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32);
#define CHAMA FUN_00122e68(self, 15, 6, 4, 250, 200, 100, 0, 0.1f, 0.3f, 0.0f, 50); FUN_00122e68(self, 15, 7, 5, 250, 200, 100, 0, 0.1f, 0.3f, 0.0f, 50);
#endif


static inline void v3set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3sub(V3 *r, V3 *a, V3 *b) { v3set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3subxy(V3 *r, V3 *a, V3 *b) { f32 x = a->x - b->x; f32 y = a->y - b->y; r->z = 0.0f; r->y = y; r->x = x; }
static inline void v3neg(V3 *r, V3 *a) { v3set(r, -a->x, -a->y, -a->z); }
static inline void v3scale(V3 *r, V3 *a, f32 k) { v3set(r, a->x * k, a->y * k, a->z * k); }
static inline f32 v3dot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }
static inline f32 v3len(V3 *a) { return sqrtf(v3dot(a, a)); }
#ifdef __mips__
static inline f32 absa(f32 x) { f32 r; __asm__("abs.s %0,%1" : "=f"(r) : "f"(x)); return r; }
static inline f32 absb(f32 x) { f32 r = x; __asm__("abs.s %0,%0" : "=f"(r) : "0"(r)); return r; }
#else
static inline f32 absa(f32 x) { return __builtin_fabsf(x); }
static inline f32 absb(f32 x) { return __builtin_fabsf(x); }
#endif
static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}
static inline s32 irnd(u32 n)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return (D_003F7278.s >> 16) % n;
}
#define ORAND(n) ((u16)(FUN_00188c60(self) % (n)))

void FUN_002f3b00(struct Self *self)
{
    V3 d, e;
    Names names;
    V3 fwd, side;
    f32 t, dz, dist;
    s32 k, r;

    t = FUN_002ca258(self);
    dz = POS(self)->z - POS(FUN_002ca6c8(self))->z;
    if (t < D_003FBD2C && absb(dz) < D_003FBD30 && !self->f4C0) {
        FUN_002f41e0(self);
        return;
    }
    if (!FUN_002cb490(self))
        return;
    {
        V3 *p = POS(self); V3 *q = &D_006CCA70; f32 x = p->x - q->x; f32 y = p->y - q->y; d.z = 0.0f; d.y = y; d.x = x;

    }
    dist = v3len(&d);
    if (self->combo > 0) {
        f32 h, len;

        v3sub(&e, POS(FUN_002ca6c8(self)), POS(self));
        h = absb(e.z);
        /* zero gravado como inteiro (mesmos bits de 0.0f): é o que mantém as duas escritas no objeto */
        ((union { f32 f; s32 i; } *)&e.z)->i = 0;
        len = sqrtf(e.x * e.x + e.y * e.y + e.z);
        if (h + h < len)
            FUN_002cae10(self, D_003E8C48);
        else
            FUN_002cae10(self, D_003E8C58);
        self->combo--;
        return;
    }
    names = D_003E8CB0;
    if (!FUN_002cb710(0.5f))
        return;
    if (self->mode == 0)
        irnd(100);
    if (D_003FBD28 < dist) {
        v3neg(&e, &d);
        v3scale(&e, &e, rsqrt_approx(e.x * e.x + e.y * e.y + e.z * e.z));
        fwd = e;
        {
            f32 s = FUN_00142c98(self->ang);

            v3set(&fwd, s, FUN_00142d50(self->ang), 0.0f);
        }
        {
            f32 c = v3dot(&fwd, &e);

            if (0.707f < c) {
                r = ORAND(100);
                k = 2;
                if (r >= 33)
                    k = (r > 65) ? 0 : 3;
            } else if (c < -0.707f) {
                k = 1;
            } else {
                f32 cs = FUN_00142d50(self->ang);

                v3set(&side, cs, -FUN_00142c98(self->ang), 0.0f);
                k = 2;
                if (0.707f < v3dot(&side, &e))
                    k = 3;
            }
        }
    } else {
        f32 m = 60.0f;

        if (t < D_003FBD24 - m) {
            r = ORAND(100);
            k = 1;
            if (r >= 70) {
                k = 3;
                if (r <= 84)
                    k = 2;
            }
        } else if (D_003FBD24 + m < t) {
            r = ORAND(100);
            k = 0;
            if (r >= 70) {
                k = 3;
                if (r <= 84)
                    k = 2;
            }
        } else if (self->mode == 0 && irnd(100) < 40) {
            k = 4;
        } else {
            r = ORAND(100);
            if (r < 10) {
                k = 0;
            } else if (r < 20) {
                k = 2;
            } else if (r < 50) {
                k = 3;
            } else {
                k = 5;
                if (r <= 79)
                    k = 0;
            }
        }
    }
    if (k == 4) {
        self->combo = (FUN_00188c60(self) & 1) + 1;
        self->mode = 1;
        return;
    }
    self->mode = 0;
    if (k == 5)
        return;
    FUN_002cae10(self, names.s[k]);
    CHAMA
}
