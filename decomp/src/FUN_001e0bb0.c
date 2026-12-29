#include "../include/function_names.h"
#include "../include/common.h"

/* Move o personagem em relacao a camera: calcula a direcao ate o alvo e a projeta nos eixos do controle. */

typedef struct V3 { f32 x, y, z; } V3;
typedef struct V2 { f32 x, y; } V2;

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;

typedef struct Weapon {
    char pad00[0xC];
    VEnt *vt;                /* 0x0C */
} Weapon;

typedef struct Actor {
    VEnt *vt;                /* 0x000 */
    char pad004[0x364];
    void *body;              /* 0x368 */
    char pad36C[0x70];
    s32 busy;                /* 0x3DC */
    char pad3E0[0x27];
    u8 flags407;             /* 0x407 */
    char pad408[0x1CC];
    s32 f5D4;                /* 0x5D4 */
    char pad5D8[0x58];
    s32 f630;                /* 0x630 */
    char pad634[0xF8];
    Weapon *weapon[22];      /* 0x72C */
    s32 slot;                /* 0x784 */
    char pad788[4];
    s32 request;             /* 0x78C */
} Actor;

typedef struct Pad {
    char pad00[0x18];
    f32 x;                   /* 0x18 */
    f32 y;                   /* 0x1C */
} Pad;

typedef struct Self {
    char pad000[0x124];
    V3 goal;                 /* 0x124 */
    char pad130[0xC];
    Actor *actor;            /* 0x13C */
    Actor *other;            /* 0x140 */
    Pad *pad;                /* 0x144 */
    char pad148[0xAC];
    u16 wait;                /* 0x1F4 */
} Self;

typedef union {
    f32 f;
    u32 u;
} Bits;

extern f32 D_006BC800[];
extern s32 FUN_001cd490(void *);
extern void FUN_001df2f0(Self *, s32);
extern f32 fabsf(f32);
extern u32 lib_fixunssfsi(f32);   /* float -> u32 (rotina da biblioteca do compilador) */

static inline V3 *vpos(Actor *a)
{
    VEnt *e = &a->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)a + e->delta);
}

static inline V3 v3_sub(const V3 *a, const V3 *b)
{
    V3 r;

    r.x = a->x - b->x;
    r.y = a->y - b->y;
    r.z = a->z - b->z;
    return r;
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z)
{
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_sub3(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_minus(V3 *r, const V3 *a, const V3 *b)
{
    V3 t;

    t.x = a->x - b->x;
    t.y = a->y - b->y;
    t.z = a->z - b->z;
    *r = t;
}

static inline void v3_delta(V3 *r, const V3 *src, Actor *a)
{
    V3 goal = *src;

    v3_sub3(r, &goal, vpos(a));
}

static inline void request(Actor *a, s32 n)
{
    Weapon *w = a->weapon[a->slot];
    VEnt *e = &w->vt[5];

    if (((s32 (*)(void *, s32))e->fn)((char *)w + e->delta, n))
        a->request = n;
}

static inline f32 inv_sqrt(f32 x)
{
    Bits c;

    c.f = x;
    c.u = lib_fixunssfsi((f32)c.u * -0.5f + 1.5973587e9f);
    return c.f;
}

static inline void v2_normalize(V2 *v)
{
    f32 s = inv_sqrt(v->x * v->x + v->y * v->y);

    v->x *= s;
    v->y *= s;
}

static inline f32 v2_dot(const V2 *a, const V2 *b)
{
    return a->x * b->x + a->y * b->y;
}

s32 FUN_001e0bb0(Self *self)
{
    V3 d;

    v3_delta(&d, &self->goal, self->actor);
    if (self->wait == 0) {
        Actor *a = self->actor;

        if (a->busy != 0 && self->other->busy == 0) {
            if (FUN_001cd490(a->body)) {
                request(self->actor, 0xA);
                self->actor->f630 = 0;
            }
        }
        if (d.z > 64.0f) {
            Actor *b = self->actor;

            if (b->busy == 0 && (b->flags407 & 1) && b->slot == 0) {
                request(b, 6);
                self->actor->f5D4 = 0;
                FUN_001df2f0(self, 5);
            }
        }
    } else {
        self->wait--;
    }
    {
        V2 v;
        V2 dir;
        V2 back;
        V2 fwd;
        V2 cam;
        V2 out;
        f32 len;
        Pad *pad;

        v.x = d.x;
        v.y = d.y;
        len = v.x * v.x + v.y * v.y;
        if (len < 576.0f)
            return 0;
        v2_normalize(&v);
        dir = v;
        dir = v;
        pad = self->pad;
        cam.x = D_006BC800[2];
        cam.y = D_006BC800[5];
        v2_normalize(&cam);
        fwd = cam;
        back.x = -fwd.x;
        back.y = -fwd.y;
        fwd.x = fwd.y;
        fwd.y = back.x;
        out.x = v2_dot(&dir, &fwd);
        out.y = v2_dot(&dir, &back);
        if (fabsf(out.x) < 0.1f)
            out.x = 0.0f;
        if (fabsf(out.y) < 0.1f)
            out.y = 0.0f;
        pad->x = out.x;
        pad->y = out.y;
    }
    return 1;
}
