#include "../include/function_names.h"
#include "../include/common.h"

/* EffectBunny::Update. Nomes sao hipoteses. */
typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct H { void *p; } H;

#define VENT(o, off) ((VE *)(*(char **)(o) + (off)))
#define VC(T, o, off) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *))e_->f)(o_ + e_->d); })
#define VC1(T, o, off, A, a) ({ char *o_ = (char *)(o); VE *e_ = VENT(o_, off); ((T (*)(void *, A))e_->f)(o_ + e_->d, a); })
#define POS(o) VC(V3 *, o, 0x8)
#define DESTROY(self) \
    if (self) { \
        VE *e = (VE *)((self)->vt + 0xA8); \
        ((void (*)(void *, s32))e->f)((char *)(self) + e->d, 3); \
    }

extern void *handle_target(H *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_addto(V3 *v, V3 *a) { v->x += a->x; v->y += a->y; v->z += a->z; }

typedef struct Emit { s32 f0; s32 f4; char *vt; s32 fC[2]; } Emit;
typedef struct Bunny {
    s32 f0;
    H h;            /* 0x04, handle do dono */
    char *vt;       /* 0x08 */
    s32 time;       /* 0x0C, quadros restantes */
    s32 total;      /* 0x10 */
    s32 done;       /* 0x14, ja' explodiu */
    s32 hidden;     /* 0x18 */
    Emit em;        /* 0x1C */
    s32 f30;        /* 0x30 */
    f32 scale;      /* 0x34 */
    f32 speed;      /* 0x38 */
    f32 factor;     /* 0x3C */
} Bunny;

typedef struct Player { s32 kind; char p4[0x68]; void *actor; char p70[0x48]; } Player;

extern s32 D_003F75AC;
extern s32 D_003F85F8;
extern Player D_006C2D60[];
extern char D_004D4600[];
extern char D_004D4658[];
extern char D_004D46B0[];
extern s64 actor_get_flags(void *);
extern void FUN_001215f8(Bunny *);
extern void FUN_001219c8(Bunny *);
extern void FUN_00155c80(V3 *, f32, void *, void *, void *, s32);

extern u32 D_003F7278;
extern char D_004D4550[];
extern char D_004D45A8[];
extern void particle_add(void *, V3 *, V3 *, f32);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline f32 rndf(void) { return (f32)(s32)rnd() * 0.000015258789f; }
static inline void randvec(V3 *r)
{
    v3_set(r, 0.0f, 0.0f, 0.0f);
    do {
        v3_set(r, 2.0f * rndf() - 1.0f, 2.0f * rndf() - 1.0f, 2.0f * rndf() - 1.0f);
    } while (r->x * r->x + r->y * r->y + r->z * r->z > 1.0f);
}

static inline Player *player(Player *t, s32 i) { return &t[i]; }
static inline void **actor_of(Player *t, s32 i)
{
    void **first = &t->actor;

    return (void **)(i * (s32)sizeof(Player) + (__SIZE_TYPE__)first);
}

s32 EffectBunny_v2(Bunny *self)
{
    V3 pos, vel, t, r1, d, r2;

    if (D_003F75AC) {
        s32 i;

        for (i = 0; i < D_003F85F8; i++) {
            void **a = actor_of(D_006C2D60, i);

            if (*a && player(D_006C2D60, i)->kind == 6
                && ((actor_get_flags(*a) & 0x800000) || *(s32 *)((char *)*a + 0x784) == 12)) {
                FUN_001215f8(self);
                DESTROY(self);
                return 0;
            }
        }
    }
    self->time--;
    if (self->total - 10 < self->time) {
        pos = *POS(handle_target(&self->h));
        pos.z += VC(f32, handle_target(&self->h), 0x38);
        {
        s32 i;
        for (i = 0; i < 30; i++) {
            randvec(&r1);
            t = r1;
            v3_scale(&vel, &t, 25.0f);
            vel.z -= rndf() * 50.0f + 20.0f;
            randvec(&r2);
            d = r2;
            v3_scale(&t, &d, 5.0f);
            v3_addto(&pos, &t);
            if (!(i & 1))
                particle_add(D_004D4550, &pos, &vel, 0.0f);
            particle_add(D_004D45A8, &pos, &vel, 0.0f);
        }
        }
    }
    if ((self->time <= 0 && !self->done)
        || ((actor_get_flags(handle_target(&self->h)) & 0x800000) && !self->done)) {
        pos = *POS(handle_target(&self->h));
        FUN_00155c80(&pos, 6.0f, D_004D4600, D_004D4658, D_004D46B0, 0);
        self->done = 1;
        self->time = 30;
        FUN_001215f8(self);
    }
    if (self->done) {
        FUN_001219c8(self);
        if (self->time <= 0) {
            DESTROY(self);
        }
    }
    return 1;
}
