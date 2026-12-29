/* FUN_002af278: um quadro de um projetil que quica: gravidade, chao, dano em quem esta perto e explosao no fim.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct HitEnt { s16 id, a, b, c; };
struct HitInfo { char p0[0x10]; s16 a[4]; s16 b[4]; u8 f20, f21; s16 p22; struct HitEnt e[4]; };
struct Self {
    char *vt;
    char p4[4];
    f32 r;                  /* 0x08 */
    char pC[4];
    u8 power;               /* 0x10 */
    char p11[0x47];
    V3 vel;                 /* 0x58 */
    s8 kind;                /* 0x64 */
    char p65[1];
    s16 yaw;                /* 0x66 */
    s16 spin;               /* 0x68 */
    char p6A[2];
    f32 limit;              /* 0x6C */
    char p70[8];
    s32 f78;
    s32 f7C;
    s32 dead;               /* 0x80 */
    char p84[8];
    void *snd;              /* 0x8C */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef void (*PFV)(void *, void *);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
#define VCALL(T, o, off, ...) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); \
    char *t_ = o_ + e_->d; ((T)e_->f)(t_, __VA_ARGS__); })
#define POS(o) ((V3 *)vget(o, 0x8))

extern u32 D_003F7278;
extern void *D_003F7368;

extern void FUN_001583e0(V3 *, V3 *, f32, f32, s32, s32, s32);
extern void FUN_00163408(f32, f32, void *, void *, u32, void *, s32, s32, s32);
extern void FUN_00182110(void *);
extern void FUN_00182558(struct Self *);
extern void FUN_00182890(V3 *, V3 *, void **, s32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern f32 world_ground_height(void *, V3 *, f32);
extern void FUN_002af810(struct Self *);
extern s32 FUN_002cb710(f32);
extern f32 sqrtf(f32);

static inline void v3set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}
static inline void v3add(V3 *r, V3 *a, V3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}
static inline f32 len3(V3 *a) { return sqrtf(a->x * a->x + a->y * a->y + a->z * a->z); }
static inline void box(V3 *lo, V3 *hi, V3 *c, f32 r)
{
    v3set(lo, c->x - r, c->y - r, c->z - r);
    v3set(hi, c->x + r, c->y + r, c->z + r);
}
static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}
static inline s32 chance(s32 n) { return (s32)(rnd() % 100) < n; }
static inline void * *at(void * *t, s32 i) { void * *p = t; p += i; return p; }
static inline void hinit(struct HitInfo *h)
{
    s32 i;

    for (i = 0; i < 4; i++)
        h->e[i].id = -1;
    h->f20 = 255;
    h->f21 = 255;
    for (i = 0; i < 4; i++) {
        h->a[i] = 0;
        h->b[i] = 0;
    }
}
static inline void hadd(struct HitInfo *h, s16 id, s16 a, s16 b)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (h->e[i].id == -1 || h->e[i].id == id) {
            h->e[i].id = id;
            h->e[i].a = a;
            h->e[i].b = b;
            h->e[i].c = 0;
            break;
        }
    }
}

void MeteorPiece_v23(struct Self *self)
{
    struct {
        V3 pos; f32 p0; V3 lo; f32 p1; V3 hi; f32 p2; void *list[64];
        struct HitInfo hit;
    } l;
    s32 bounce, stop, capped;

    if (self->dead)
        return;
    bounce = 0;
    stop = 0;
    capped = 0;
    l.pos = *POS(self);
    v3add(&l.pos, &l.pos, &self->vel);
    self->vel.z += -0.16666667f;
    if (self->vel.z < -10.0f) {
        self->vel.z = -10.0f;
        capped = self->kind != 0;
    }
    FUN_00182558(self);
    self->yaw += self->spin;
    if (!capped) {
        f32 h = world_ground_height(D_003F7368, &l.pos, 4.0f) + self->r;

        if (l.pos.z <= h) {
            if (len3(&self->vel) < 1.0f) {
                stop = 1;
            } else {
                if (h - l.pos.z > 18.0f) {
                    self->vel.x = -self->vel.x;
                    self->vel.y = -self->vel.y;
                }
                l.pos.z = h;
                FUN_002af810(self);
                bounce = 1;
            }
        }
        if (FUN_002cb710(0.13f)) {
            f32 r = self->r;
            void **list = l.list;
            void **lp;
            s32 k;

            box(&l.lo, &l.hi, &l.pos, r);
            FUN_00182890(&l.lo, &l.hi, list, 64);
            hinit(&l.hit);
            hadd(&l.hit, 21, 1, 1);
#ifdef __mips__
            __asm__("" : "=r"(lp) : "0"(list)); /* copia do endereco da lista num registrador proprio */
#else
            lp = list;
#endif
            k = 0;
            if (l.list[0]) {
                do {
                    if (*at(lp, k) != self)
                        FUN_00163408(10.0f, 10.0f, *at(lp, k), self, 0x806020, &l.hit, 0, 0, 0);
                    k++;
                } while (*at(lp, k));
            }
        }
    }
    if (l.pos.z < self->limit)
        stop = 1;
    if (stop) {
        FUN_00182110(self);
        if (chance(35))
            FUN_001a4640(self->snd, &l.pos, 1.0f);
        self->dead = 1;
        return;
    }
    FUN_001583e0(&l.pos, &self->vel, (f32)self->power, 0.25f, 0, self->f78, self->f7C);
    if (bounce)
        self->spin = self->spin / 2;
    VCALL(PFV, self, 0x10, &l.pos);
}
