/* FUN_0030b158: decide o próximo ataque de um inimigo conforme a distância e o ângulo até o alvo, com sorteio. Devolve 1
 * se um ataque começou. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
typedef struct Handle { void *ref; } Handle;
struct Target { char p0[0x3DC]; s32 f3DC; char p3E0[0x3A4]; s32 state; };
struct Self {
    char *vt;
    s16 yaw;
    char p6[0x52];
    s8 mode;                /* 0x58 */
    char p59[0x1F];
    char f78[0x58];
    Handle target;          /* 0xD0 */
    char pD4[0x21C];
    char f2F0[0xE8];
    s32 attack;             /* 0x3D8 */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFR)(V3 *, void *);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vget(o, 0x8))

extern u32 D_003F7278;
extern void *D_003F7368;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern f32 FUN_001bc138(void *, V3 *, V3 *, s32, f32);
extern void *handle_target(Handle *);
extern void StandardTarget_v5(void *, void *);
extern s32 FUN_002cb710(f32);
extern void FUN_0030aab8(struct Self *);
extern void FUN_0030b9d0(struct Self *, s32);
extern s32 FUN_0030eae0(void *);
extern void FUN_0030f148(void *, s32);
extern s32 lib_dpcmp(f64, f64);
extern s32 lib_fixunssfsi(f32);
extern f64 lib_fptodp(f32);
extern f32 sqrtf(f32);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3scale(V3 *r, V3 *a, f32 k)
{
    v3set(r, a->x * k, a->y * k, a->z * k);
}
static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}
static inline void v3sub(V3 *r, V3 *a, V3 *b)
{
    v3set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}
static inline f32 rsqrt_approx(f32 v)
{
    union { f32 f; u32 i; } u;

    u.f = v;
    u.i = lib_fixunssfsi((f32)u.i * -0.5f + 1.5973587e9f);
    return u.f;
}
#define GT(v, k) (FUN_00345528(FUN_00345a88(v), k) > 0)
#define START(n) { self->attack = n; FUN_0030b9d0(self, 3); return 1; }

static inline s32 less(s32 a, s32 b) { return a < b; }
static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline s32 chance(s32 n) { return (s32)(rnd() % 100) < n; }

s32 FUN_0030b158(struct Self *self)
{
    struct {
        V3 a; f32 p0; V3 b; f32 p1; V3 c; f32 p2; V3 d; f32 p3; V3 e; f32 p4; V3 f; f32 p5; V3 g; f32 p6; V3 h; f32 p7;
        V3 i;
        f32 p8;
    } l;
    s8 m = self->mode;
    f32 len, dot;
    s32 ahead;

    if ((s8)m != 0 && (s8)m != 2)
        return 0;
    if (self->mode == 2 && FUN_0030eae0(self->f2F0))
        return 0;
    {
        void *ref = self->target.ref;

#ifdef __mips__
        asm("nop\n\tnop"); /* preenchimento de laço curto do montador original */
#endif
        if (!ref)
            return 0;
    }
    {
        s32 st = ((struct Target *)handle_target(&self->target))->state;

        if (st < 6 && !less(st, 3))
            return 0;
    }
    l.a = *POS(self);
    l.b = *POS(handle_target(&self->target));
    v3sub(&l.c, &l.b, &l.a);
    len = sqrtf(l.c.x * l.c.x + l.c.y * l.c.y);
    l.d = l.c;
    l.d.z = 0.0f;
    if (l.d.x * l.d.x + l.d.y * l.d.y == l.d.z) {
        v3set(&l.e, 1.0f, 0.0f, 0.0f);
        l.d = l.e;
    }
    v3scale(&l.d, &l.d, rsqrt_approx(l.d.x * l.d.x + l.d.y * l.d.y + l.d.z * l.d.z));
    l.e = l.d;
    {
        f32 s = FUN_00142c98(self->yaw);

        v3set(&l.e, s, FUN_00142d50(self->yaw), 0.0f);
    }
    dot = l.d.x * l.e.x + l.d.y * l.e.y + l.d.z * l.e.z;
    {
        s32 b = less(lib_dpcmp(lib_fptodp(dot), 0.8), 1);
        asm("" : "=r"(b) : "0"(b)); /* impede juntar o teste com o ^ 1 */
        ahead = b ^ 1;
    }
    {
        s32 armed = ((struct Target *)handle_target(&self->target))->f3DC;

        if (len < 1000.0f && armed && GT(dot, 0.9))
            START(0)
    }
    if (ahead) {
        if (len >= 360.0f && len <= 432.0f && GT(dot, 0.99)) {
            v3set(&l.e, 0.0f, 0.0f, 1.0f);
            {
                V3 *p = POS(self);

                v3scale(&l.g, &l.e, 36.0f);
                v3add(&l.f, p, &l.g);
                p = POS(handle_target(&self->target));
                v3scale(&l.i, &l.e, 36.0f);
                v3add(&l.h, p, &l.i);
            }
            v3sub(&l.g, &l.h, &l.f);
            if (FUN_001bc138(D_003F7368, &l.f, &l.g, 15, 1.0f) == -1.0f)
                START(5)
        }
        if (len <= 100.0f && GT(dot, 0.95)) {
            if (chance(30)) {
                FUN_0030b9d0(self, 2);
                StandardTarget_v5(self->f78, handle_target(&self->target));
                FUN_0030f148(self->f2F0, chance(50) ? 2 : 3);
                return 1;
            }
            START(4)
        }
        if (FUN_002cb710(0.2f) && chance(30)) {
            if (len > 130.0f && len < 168.0f && GT(dot, 0.95))
                START(3)
            if (len <= 190.0f && GT(dot, 0.9) && chance(50))
                START(2)
            if (len <= 182.0f && l.c.z < 20.0f)
                START(1)
        }
    }
    if (self->mode != 2) {
        FUN_0030aab8(self);
        FUN_0030b9d0(self, 2);
        return 1;
    }
    return 0;
}
