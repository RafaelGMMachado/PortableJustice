/* SpellWhirlwind: desenha um trecho da espiral de particulas. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;
typedef struct Info { char pad0[0x48]; u8 kind; } Info;
typedef struct Hero {
    char pad0[0x100];
    char data[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Hero;
typedef struct Owner {
    VEnt *vt;
    char pad4[0x260 - 4];
    char **mgr;             /* 0x260 */
    char pad264[0x368 - 0x264];
    s32 player;             /* 0x368 */
    char pad36C[0x3DC - 0x36C];
    s32 alt;                /* 0x3DC */
} Owner;

/* SpellWhirlwind (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Whirl {
    s32 x0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Hero *hero;             /* 0x0C */
    Owner *owner;           /* 0x10 */
    f32 x14;
    s32 x18;
    char pad1C[0x2C - 0x1C];
    void *vt;               /* 0x2C */
    f32 x30, x34;
    f32 maxHealth;          /* 0x38 */
    f32 radius;             /* 0x3C */
    f32 x40, x44, x48, x4C, x50;
    s32 x54, x58, x5C, x60;
    f32 x64;
    s32 state;              /* 0x68 */
    s32 timer;              /* 0x6C */
    s32 limit;              /* 0x70 */
    s32 sound;              /* 0x74 */
    f32 power;              /* 0x78 */
    s32 x7C, x80, pad84;
    s64 flags[32];          /* 0x088 */
    Handle target[32];      /* 0x188 */
    s32 beam[3];            /* 0x208 */
    s32 active;             /* 0x214 */
} Whirl;

extern s32 D_003F736C;
extern V3 D_004D5838;
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void particle_add(char *, V3 *, V3 *, f32);

extern char D_006C60C0[], D_006C6118[], D_006C6170[], D_006C61C8[], D_006C6220[];
extern void FUN_0018b530(char *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);

typedef Obj *(*GetFn)(void *);
typedef s32 (*IntFn)(void *);
typedef f32 (*FltFn)(void *);
typedef V3 *(*PosFn)(void *);
static inline Obj *v_obj(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((GetFn)e->fn)((char *)o + e->delta); }
static inline s32 v_int(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((IntFn)e->fn)((char *)o + e->delta); }
static inline f32 v_flt(void *p, s32 i) { Obj *o = p; VEnt *e = &o->vt[i]; return ((FltFn)e->fn)((char *)o + e->delta); }
static inline V3 *v_pos(void *p) { Obj *o = p; VEnt *e = &o->vt[1]; return ((PosFn)e->fn)((char *)o + e->delta); }
static inline void v_set(void *p, s32 i, void *a, s32 b)
{
    Obj *o = p;
    VEnt *e = &o->vt[i];

    ((void (*)(void *, void *, s32))e->fn)((char *)o + e->delta, a, b);
}
static inline void v_set1(void *p, s32 i, s32 a)
{
    Obj *o = p;
    VEnt *e = &o->vt[i];

    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, a);
}

static inline void vset(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void vmul(V3 *r, V3 *a, f32 k) { vset(r, a->x * k, a->y * k, a->z * k); }
static inline void vadd(V3 *r, V3 *a, V3 *b) { vset(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void vsub(V3 *r, V3 *a, V3 *b) { vset(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void vscale(V3 *v, f32 k) { v->x *= k; v->y *= k; v->z *= k; }
static inline void vinc(V3 *v, V3 *b) { v->x += b->x; v->y += b->y; v->z += b->z; }
static inline void vdec(V3 *v, V3 *b) { v->x -= b->x; v->y -= b->y; v->z -= b->z; }
static inline f32 vdot(V3 *a, V3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

static inline u32 irand(Whirl *s)
{
    s->seed = s->seed * 0x19660D + 0x3C6EF35F;
    return s->seed >> 16;
}
static inline f32 frand(Whirl *s) { return (f32)(s32)irand(s) * 0.000015258789f; }
static inline void vrand(V3 *v, Whirl *s)
{
    v->x = 2.0f * frand(s) - 1.0f;
    v->y = 2.0f * frand(s) - 1.0f;
    v->z = 2.0f * frand(s) - 1.0f;
}
static inline void vball(V3 *out, V3 *v, Whirl *s)
{
    vset(v, 0.0f, 0.0f, 0.0f);
    do {
        vrand(v, s);
    } while (vdot(v, v) > 1.0f);
    *out = *v;
}

void FUN_0022b6d8(Whirl *self, s32 step, s32 mul, s32 from, s32 to, f32 h)
{
    V3 wind, p, q, t60, t70, t80, t90, tA0, tB0;
    f32 r, k;
    s32 i, j, n;

    {
        f32 c = FUN_00142c98(D_003F736C * 1250);

        vset(&wind, c, FUN_00142d50(D_003F736C * 1250), 0.0f);
    }
    p = *v_pos(self->owner);
    r = self->x34;
    k = 1.0f;
    if (self->timer < 60 && self->state == 1)
        k = self->timer / 60.0f * 0.75f + 0.25f;
    for (i = from; i < to; i++) {
        s32 ang = mul * i;
        f32 c;

        ang *= step;
        c = FUN_00142c98(ang);
        vset(&q, c, FUN_00142d50(ang), 0.0f);
        p.x = v_pos(self->owner)->x + q.x * r;
        p.y = v_pos(self->owner)->y + q.y * r;
        p.z += self->x44 * k;
        vscale(&q, self->x4C);
        r += self->x48;
        if (i % 9) {
            t60 = p;
            t60.z = v_pos(self->owner)->z + 5.0f;
            {
                V3 *o = v_pos(self->owner);

                vset(&t70, p.x - o->x, p.y - o->y, (p.z - o->z) * 0.1f);
            }
            particle_add(D_006C6170, &t60, &t70, 0.0f);
        }
        vmul(&t80, &wind, 0.5f);
        vmul(&t60, &t80, r);
        vinc(&p, &t60);
        vball(&t90, &tA0, self);
        vmul(&t70, &t90, 4.0f);
        vadd(&t60, &p, &t70);
        if (i >= 4 && i <= 14) {
            if (self->state == 1)
                FUN_0018b530(D_006C6220, 35, 25, 15, (s32)((self->power * 0.5f - 0.5f) * 150.0f + 25.0f), 35, 25, 15,
                             30.0f, 2.0f, -15.0f, 0, 0, 1, 6, 0);
            particle_add(D_006C6220, &p, &D_004D5838, 0.0f);
            particle_add(D_006C60C0, &t60, &D_004D5838, 0.0f);
        }
        particle_add(D_006C6118, &t60, &D_004D5838, 0.0f);
        particle_add(D_006C6118, &t60, &D_004D5838, 0.0f);
        vscale(&q, self->power * 2.0f);
        if (irand(self) % 100 < 15) {
            n = 2;
            if (step > 200)
                n = 4;
            for (j = 0; j < n; j++) {
                vball(&t90, &tB0, self);
                vmul(&t80, &t90, 2.0f);
                vadd(&t70, &p, &t80);
                t60 = t70;
                particle_add(D_006C61C8, &t60, &q, 0.0f);
                particle_add(D_006C61C8, &t60, &q, 0.0f);
            }
        }
    }
}
