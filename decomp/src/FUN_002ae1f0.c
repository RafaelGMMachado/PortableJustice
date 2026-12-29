/* FUN_002ae1f0: um quadro de um projétil que quica: aplica gravidade, bate no chão, fere quem está perto, solta fagulhas e
 * estilhaços e ajusta a luz. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };
struct Light { char p0[0x1C]; f32 r0, i0, r1, i1; };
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
    struct Light light;     /* 0x64 */
    char p90[4];
    V3 pos;                 /* 0x94 */
    char pA0[4];
    s8 falling;             /* 0xA4 */
    s8 lit;                 /* 0xA5 */
    s8 kind;                /* 0xA6 */
    char pA7[5];
    f32 floor;              /* 0xAC */
    f32 limit;              /* 0xB0 */
    s16 yaw;                /* 0xB4 */
    s16 spin;               /* 0xB6 */
    char pB8[8];
    s64 mask;               /* 0xC0 */
    s32 fC8;
    s32 fCC;
    s32 dead;               /* 0xD0 */
    char pD4[0x14];
    void *snd[3];           /* 0xE8 */
};

#define VENT(o, off) ((struct VE *)(*(char **)(o) + (off)))

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);
typedef void (*PFV)(void *, void *);
typedef void (*PFR)(V3 *, void *);
typedef s32 (*PFII)(void *, s32);

static inline void *vget(void *o, s32 off) { struct VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
#define VCALL(T, o, off, ...) ({ char *o_ = (char *)(o); struct VE *e_ = VENT(o_, off); \
    char *t_ = o_ + e_->d; ((T)e_->f)(t_, __VA_ARGS__); })
#define POS(o) ((V3 *)vget(o, 0x8))

extern u32 D_003F7278;
extern u32 D_003F727C;
extern void *D_003F7368;
extern char D_006CB250[];

extern void FUN_001583e0(V3 *, V3 *, f32, f32, s32, s32, s32);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, void *, f32 *, s32 *, V3 *);
extern void FUN_00173298(void *);
extern void *FUN_0017b380(s32);
extern void FUN_00182110(void *);
extern void FUN_00182558(struct Self *);
extern void FUN_00182890(V3 *, V3 *, void **, s32);
extern u32 FUN_00188c60(void *);
extern void FUN_00188d68(V3 *, void *);
extern void particle_add(void *, V3 *, V3 *, f32);
extern s32 FUN_001a4640(void *, V3 *, f32);
extern f32 world_ground_height(void *, V3 *, f32);
extern void FUN_002aeb38(struct Self *);
extern void MeteorPiece_construct(void *, void *, void *);
extern s32 FUN_002cb710(f32);
extern s32 lib_rand(void);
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
static inline void v3cp(V3 *r, V3 *a) { v3set(r, a->x, a->y, a->z); }
static inline f32 len3(V3 *a) { return sqrtf(a->x * a->x + a->y * a->y + a->z * a->z); }
static inline void box(V3 *lo, V3 *hi, V3 *c, f32 r)
{
    v3set(lo, c->x - r, c->y - r, c->z - r);
    v3set(hi, c->x + r, c->y + r, c->z + r);
}
static inline void v3zero(V3 *v) { v3set(v, 0.0f, 0.0f, 0.0f); }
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

void Meteor_v23(struct Self *self)
{
    struct {
        V3 a; f32 p0; V3 b; f32 p1; V3 c; f32 p2; V3 d; f32 p3; V3 e; f32 p4; union { V3 f; void *list[64]; } u;
        struct HitInfo hit;
    } l;
    s32 bounce, stop, capped;

    if (self->dead)
        return;
    v3zero(&l.a);
    bounce = 0;
    stop = 0;
    capped = 0;
    v3zero(&l.b);
    l.c = *POS(self);
    self->yaw += self->spin;
    v3cp(&l.d, &self->vel);
    v3add(&l.c, &l.c, &l.d);
    self->vel.z += -0.16666667f;
    if (self->vel.z < -10.0f) {
        self->vel.z = -10.0f;
        capped = self->kind != 0;
    }
    FUN_00182558(self);
    self->pos = l.c;
    FUN_00173298(&self->light);
    if (!self->falling && self->vel.z < 0.0f)
        self->falling = 1;
    if (self->falling) {
        if (!capped) {
            f32 h = world_ground_height(D_003F7368, &l.c, 4.0f) + self->r;

            if (l.c.z <= h) {
                if (len3(&self->vel) < 1.0f) {
                    stop = 1;
                } else {
                    if (h - l.c.z > 18.0f) {
                        self->vel.x = -self->vel.x;
                        self->vel.y = -self->vel.y;
                    }
                    l.c.z = h;
                    self->floor = h - self->r;
                    FUN_002aeb38(self);
                    bounce = 1;
                }
            }
            if (FUN_002cb710(0.13f)) {
                f32 r = self->r;
                void **list = l.u.list;
                void **lp;
                s32 k;

                box(&l.d, &l.e, &l.c, r);
                FUN_00182890(&l.d, &l.e, list, 64);
                hinit(&l.hit);
                hadd(&l.hit, 21, 1, 1);
#ifdef __mips__
                asm("" : "=r"(lp) : "0"(list)); /* cópia do endereço da lista num registrador próprio */
#else
                lp = list;
#endif
                k = 0;
                if (l.u.list[0]) {
                    do {
                        if (*at(lp, k) != self)
                            FUN_00163408(20.0f, 20.0f, *at(lp, k), self, 0x806020, &l.hit, 0, 0, 0);
                        k++;
                    } while (*at(lp, k));
                }
            }
        }
        if (self->falling && l.c.z < self->limit)
            stop = 1;
    }
    if (stop) {
        if (chance(40))
            FUN_001a4640(self->snd[lib_rand() % 3], &l.c, 1.0f);
        FUN_00182110(self);
        self->dead = 1;
        return;
    }
    if (!self->fCC || self->kind > 0)
        FUN_001583e0(&l.c, &self->vel, (f32)self->power, 1.0f, 0, self->fC8, self->fCC);
    if (bounce) {
        f32 k = 20.0f;
        s32 n = 20;
        s32 m;

        if (self->kind >= 2) {
            k = 5.0f;
            n = 5;
        }
        if (n)
            for (m = n; m; m--) {
            FUN_00188d68(&l.e, self);
            v3scale(&l.d, &l.e, k);
            l.a = l.d;
            if (l.a.z < 0.0f)
                l.a.z = -l.a.z;
            FUN_00188d68(&l.u.f, self);
            v3scale(&l.e, &l.u.f, 20.0f);
            v3add(&l.d, &l.c, &l.e);
            l.b = l.d;
            particle_add(D_006CB250, &l.b, &l.a, 0.0f);
        }
        if (self->kind == 1) {
            if (chance(25)) {
                s32 cnt, m, k;
                u32 q = FUN_00188c60(self) % 3;
                k = q & 0xFFFF;
                asm("" : : "r"(q)); /* mantém q vivo: a máscara vai para outro registrador */
                cnt = k + 2;
                asm("" : : "r"(k)); /* idem para k */
                if (cnt)
                    for (m = cnt; m; m--) {
                    void *o = FUN_0017b380(0x90);

                    MeteorPiece_construct(o, self, self->snd[lib_rand() % 3]);
                }
                D_003F727C = D_003F727C * 0x19660D + 0x3C6EF35F;
                self->mask = 1 << (D_003F727C >> 16 & 3);
            }
            self->spin = 4000;
        } else {
            self->spin = self->spin / 2;
        }
    }
    if (!self->lit) {
        if (bounce) {
            struct Light *p = &self->light;

            p->r0 = 240.0f;
            p->i0 = 1.0f / (240.0f * 240.0f);
            p->r1 = 240.0f;
            p->i1 = 1.0f / (240.0f * 240.0f);
            self->lit = 1;
        }
    } else if (self->light.r0 > 24.0f) {
        struct Light *p = &self->light;
        f32 r = self->light.r0 - 12.0f;
        f32 i = 1.0f / (r * r);

        p->r1 = r;
        p->i0 = i;
        p->r0 = r;
        p->i1 = i;
    }
    VCALL(PFV, self, 0x10, &l.c);
}
