/* FUN_00321a88: emissor temporizado (hipotese); a cada 0,05 s solta particulas
 * e, a cada 5 quadros, aplica dano em quem estiver na caixa ao redor. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *fn; };
typedef unsigned int u64t __attribute__((mode(DI)));

typedef struct Self {
    struct VEnt *vt;            /* 0x00 */
    char p4[0x58];
    f32 power;                  /* 0x5C */
    char p60[4];
    f32 life;                   /* 0x64 */
    f32 timer;                  /* 0x68 */
    s32 p6c;
    s32 state;                  /* 0x70 */
    s32 burst;                  /* 0x74 */
} Self;

extern struct { u32 seed; } D_003F7278;
extern struct { s32 n; } D_003F736C;
extern char D_006D16C0[];
extern char D_006D1718[];
extern char D_006D1770[];
extern s32 lib_fixunssfsi(f32);
extern f32 sqrtf(f32);
extern f32 FUN_00188c88(Self *);
extern V3 FUN_00188d68(Self *);
extern void particle_add(void *e, V3 *pos, V3 *vel, f32 t);
extern void FUN_00181bb8(u64t *mask);
extern void FUN_00182890(V3 *lo, V3 *hi, void **list, s32 max);
extern void FUN_00181bd0(void);
#ifdef __mips__
extern s32 FUN_00163408(void *who, Self *by, f32 lo, f32 hi, u32 flags, s32 unused, f32 *outAmt, s32 *outX, V3 *pdir);
#else
extern s32 FUN_00163408(f32 lo, f32 hi, void *who, Self *by, u32 flags, s32 unused, f32 *outAmt, s32 *outX, V3 *pdir);
#endif

struct L { void *p[12]; };
static inline V3 *position(Self *o)
{
    struct VEnt *e = &o->vt[1];
    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frand(void)
{
    return (f32)(s32)rnd() * 0.000015258789f;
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

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void randdir(V3 *out)
{
    out->x = 2.0f * frand() - 1.0f;
    out->y = 2.0f * frand() - 1.0f;
    out->z = 2.0f * frand() - 1.0f;
}

static inline void v3_add(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_mul(V3 *r, V3 *a, f32 k)
{
    v3_set(r, a->x * k, a->y * k, a->z * k);
}

static inline void v3_scale(V3 *v, f32 s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void FUN_00321a88(Self *self)
{
    V3 pos;
    V3 vel;
    V3 n;
    V3 t;
    struct L list;
    u64t mask;
    s32 i;
    s32 j;

    if (self->life > 3.088994f) {
        self->life = 0.0f;
        self->state = 0;
        return;
    } else {
        self->timer += 0.016666668f;
        if (!(self->timer > 0.05f))
            return;
        {
            if (self->burst) {
                for (j = 0; j < 40; j++) {
                    V3 *p = position(self);
                    V3 *d = &t;

                    randdir(&t);
                    { f32 s = invsqrt(t.x * t.x + t.y * t.y + t.z * t.z); v3_scale(d, s); }
                    n = *d;
                    v3_mul(&vel, &n, 40.0f);
                    v3_add(&pos, p, &vel);
                    pos.z = position(self)->z;
                    v3_set(&vel, 0.0f, 0.0f, 100.0f);
                    particle_add(D_006D1718, &pos, &vel, 0.0f);
                    vel.z = 50.0f;
                    particle_add(D_006D1770, &pos, &vel, 0.0f);
                }
            } else {
                f32 a = (FUN_00188c88(self) - 0.5f) * 5.0f;
                f32 b = (FUN_00188c88(self) - 0.5f) * 5.0f;

                v3_set(&pos, a, b, 48.0f);
                vel = FUN_00188d68(self);
                {
                    f32 s = 1.0f / sqrtf(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
                    v3_scale(&vel, s);
                }
                v3_mul(&n, &vel, 4.0f);
                vel = n;
                v3_add(&n, &vel, position(self));
                vel = n;
                particle_add(D_006D16C0, &vel, &pos, 0.0f);
            }
        }
        if (D_003F736C.n % 5 == 0) {
            f32 r = 40.0f;
            f32 lo, hi;

            if (self->burst)
                r = 30.0f;
            i = 0;
            {
                V3 *p = position(self);
                v3_set(&vel, r, r, r);
                v3_sub(&pos, p, &vel);
            }
            {
                V3 *p = position(self);
                v3_set(&n, r, r, r + r);
                v3_add(&vel, p, &n);
            }
            mask = 0x2000800200LL;
            FUN_00181bb8(&mask);
            FUN_00182890(&pos, &vel, list.p, 12);
            FUN_00181bd0();
            lo = self->power;
            hi = self->power + self->power * FUN_00188c88(self) * 0.2f;
#ifdef __mips__
if (list.p[0] != 0) { loop: do { if (list.p[i] == self) goto prox; { u32 fl = 0; if ((s32)(rnd() % 100) <= 19) fl = 0x4000000; FUN_00163408(list.p[i], self, lo, hi, fl, 0, 0, 0, 0); } prox: i++; } while (0); if (list.p[i] != 0) goto loop; }
#else
if (list.p[0] != 0) { loop: do { if (list.p[i] == self) goto prox; { u32 fl = 0; if ((s32)(rnd() % 100) <= 19) fl = 0x4000000; FUN_00163408(lo, hi, list.p[i], self, fl, 0, 0, 0, 0); } prox: i++; } while (0); if (list.p[i] != 0) goto loop; }
#endif
        }
    }
    self->timer = 0.0f;
}
