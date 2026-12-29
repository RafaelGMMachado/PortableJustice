/* FUN_0012c1f0: passo de um redemoinho preso ao dono: aumenta o raio dele, solta particulas em espiral, escurece o
 * modelo aos poucos e, no fim do tempo, desfaz tudo e se apaga. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Obj {
    VE *vt;
    char p4[0x364];
    s32 index;              /* 0x368 */
    char p36C[0x78];
    s32 f3E4;
} Obj;
typedef struct H { void *p; } H;
typedef struct Mat { f32 m[12]; } Mat;
typedef struct Emit { s32 on; s32 id; } Emit;
typedef struct Node { struct Node *next; s32 f4, f8; Obj *obj; } Node;
typedef struct Radius { f32 v; char p4[0xB4]; } Radius;
typedef struct Player { char p0[0x44]; f32 radius; f32 base; char p4C[0x6C]; } Player;
typedef union Game {
    Player pl[2];
    struct { char p0[0x44]; Radius v[2]; } r;
} Game;

typedef struct Self {
    s32 f0;
    H h;                    /* 0x04 */
    VE *vt;                 /* 0x08 */
    f32 grow;               /* 0x0C */
    f32 bonus;              /* 0x10 */
    s32 limit;              /* 0x14 */
    s32 time;               /* 0x18 */
    f32 far_;               /* 0x1C */
    f32 near_;              /* 0x20 */
    s32 dark;               /* 0x24 */
    s32 closing;            /* 0x28 */
    s32 done;               /* 0x2C */
    s32 many;               /* 0x30 */
    f32 scale;              /* 0x34 */
    Node *list;             /* 0x38 */
    Emit emit;              /* 0x3C */
    Mat m;                  /* 0x44 */
} Self;

extern u32 D_003F7278;
extern s32 D_003F736C;
extern V3 D_004D5838;
extern char D_004D4FA0[], D_004D4FF8[];
extern Game D_006C2D60;

extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void FUN_00143018(Mat *, BYREF(V3), s32);
extern s64 actor_get_flags(void *);
extern s32 FUN_0018ac88(void);
extern void FUN_0018ad50(s32);
extern void FUN_0018ad88(s32);
extern void FUN_0018adc8(s32, Mat *);
extern s32 FUN_0018af88(s32);
extern void particle_add(char *, V3 *, V3 *, f32);
extern Obj *handle_target(H *);

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_scale(V3 *r, V3 *a, f32 k) { v3_set(r, a->x * k, a->y * k, a->z * k); }
static inline u32 rnd(void) { D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F; return D_003F7278 >> 16; }
static inline s32 alive(Emit *e) { return FUN_0018af88(e->id); }
static inline void eend(Emit *e) { FUN_0018ad88(e->id); }
static inline void *vobj(void *o, s32 n)
{
    VE *e = &((Obj *)o)->vt[n];

    return ((void *(*)(void *))e->f)((char *)o + e->d);
}
static inline s32 vint(void *o, s32 n)
{
    VE *e = &((Obj *)o)->vt[n];

    return ((s32 (*)(void *))e->f)((char *)o + e->d);
}
static inline f32 vflt(void *o, s32 n)
{
    VE *e = &((Obj *)o)->vt[n];

    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}
static inline f32 *radius(s32 i)
{
    Game *g = &D_006C2D60;
    Radius *p = g->r.v;

    return &p[i].v;
}

s32 EffectLevelUp_v2(Self *self)
{
    V3 p, dir, at, vel, t40, t50, t60, t70;
    f32 life, turn, step, r;

    {
        Obj *m = vobj(handle_target(&self->h), 41);
        VE *e = &m->vt[10];

        ((void (*)(void *, f32))e->f)((char *)m + e->d, vflt(vobj(handle_target(&self->h), 41), 11) + self->grow);
    }
    if (actor_get_flags(handle_target(&self->h)) & 0x100000)
        *radius(handle_target(&self->h)->index) += self->bonus;
    life = (s32)(self->scale * 0.5f * 60.0f) - 30.0f;
    turn = self->scale * 0.15f;
    step = self->scale * 10.0f;
    r = 45.0f;
    if (self->closing && !self->done) {
        self->far_ -= step;
        if (self->far_ < 0.0f) {
            self->far_ = 0.0f;
            self->done = 1;
        }
    }
    if (!self->done) {
        Emit *em = &self->emit;
        s32 i;

        if (!self->emit.on) {
            em->id = FUN_0018ac88();
            self->emit.on = 1;
        }
        {
            V3 *q = vobj(handle_target(&self->h), 1);
            s32 ang = vint(handle_target(&self->h), 3);

            p = *q;
            FUN_00143018(&self->m, BYREF_ARG(p), ang);
        }
        if (!alive(em)) {
            em->id = FUN_0018ac88();
            self->emit.on = 1;
        }
        FUN_0018ad50(em->id);
        FUN_0018adc8(em->id, &self->m);
        for (i = 0; i < self->near_; i += 3) {
            s32 ang;

            p = D_004D5838;
            p.z += self->far_ - i;
            ang = (s32)(i * 500 * self->scale) + (s32)(D_003F736C * 250 * self->scale);
            v3_set(&dir, FUN_00142c98(ang), FUN_00142d50(ang), 0.0f);
            v3_scale(&t40, &dir, r);
            v3_add(&at, &p, &t40);
            v3_set(&vel, dir.x, dir.y, dir.z);
            v3_sub(&t50, &p, &at);
            v3_scale(&t40, &t50, 0.6f);
            vel.x = t40.x * self->scale;
            vel.y = t40.y * self->scale;
            if (self->closing) {
                v3_sub(&t70, &D_004D5838, &at);
                v3_scale(&t60, &t70, -0.125f);
                v3_scale(&t40, &t60, self->scale);
                vel = t40;
            }
            particle_add(D_004D4FA0, &at, &vel, life);
            if ((s32)(rnd() % 100) < 8) {
                v3_scale(&vel, &vel, self->scale * 1.25f);
                particle_add(D_004D4FF8, &at, &vel, life);
            }
            r -= turn * 3.0f;
        }
        eend(em);
        if (!self->done) {
            f32 k;
            s32 alpha;

            self->dark++;
            k = self->dark / 30.0f * self->scale;
            if (k > 1.0f)
                k = 1.0f;
            alpha = (s32)(k * 200.0f + 0.0f);
            {
                Obj *m = vobj(handle_target(&self->h), 39);
                VE *e = &m->vt[13];

                ((void (*)(void *, u32))e->f)((char *)m + e->d, (alpha << 24) | 0x151719);
            }
        }
    }
    if (self->near_ >= self->far_)
        self->closing = 1;
    else
        self->near_ += step;
    self->time++;
    if (self->time > self->limit) {
        if (self->many) {
            Node *n;

            for (n = self->list; n; n = n->next) {
                if (n->obj) {
                    Obj *m = vobj(n->obj, 42);
                    VE *e = &m->vt[14];

                    ((void (*)(void *, f32))e->f)((char *)m + e->d, 1.0f);
                }
            }
        }
        {
            Obj *m = vobj(handle_target(&self->h), 41);
            VE *e = &m->vt[10];

            ((void (*)(void *, f32))e->f)((char *)m + e->d, vflt(vobj(handle_target(&self->h), 41), 9));
        }
        if (actor_get_flags(handle_target(&self->h)) & 0x100000) {
            Obj *o = handle_target(&self->h);

            o->f3E4 = 0;
            D_006C2D60.pl[o->index].radius = D_006C2D60.pl[o->index].base;
        }
        if (self) {
            VE *e = &self->vt[21];

            ((void (*)(void *, s32))e->f)((char *)self + e->d, 3);
        }
    }
    return 1;
}
