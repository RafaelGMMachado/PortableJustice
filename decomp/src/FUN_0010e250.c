/* Câmera seguindo um ator: aproxima-se em órbita atrás dele enquanto o parâmetro não passa de 1; sem ator (ou no fim)
   devolve o controle. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_float.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

struct Actor;

typedef struct VEntry {
    s16 delta;
    s16 index;
    void *func;
} VEntry;

typedef struct ActorVt {
    VEntry e0;
    VEntry position;      /* 0x08 */
    VEntry e[5];
    VEntry height;        /* 0x38 */
} ActorVt;

typedef struct Actor {
    ActorVt *vt;          /* 0x00 */
    s16 angle;            /* 0x04 */
} Actor;

typedef struct Camera {
    char pad0[0xFC];
    s16 angle;            /* 0xFC */
    char padFE[2];
    V3 center;            /* 0x100 */
    s32 lift;             /* 0x10C */
    f32 radius;           /* 0x110 */
    Actor *actor;         /* 0x114 */
    char pad118[0x10];
    f32 t;                /* 0x128 */
    f32 step;             /* 0x12C */
    f32 held;             /* 0x130 */
    char pad134[0xA];
    s16 pitch0;           /* 0x13E */
    char pad140[2];
    s16 pitch1;           /* 0x142 */
} Camera;

extern V3 D_006BC8F0;

extern s32 lib_fixunssfsi(f32 v); /* float para inteiro sem sinal (libgcc) */

extern f32 FUN_00141158(f32 t, f32 p0, f32 p1, f32 m0, f32 m1);
extern s16 FUN_001440e0(s32 a, s32 b, f32 t, f32 m0, f32 m1);
extern f32 FUN_00142c98(s32 angle); /* seno */
extern f32 FUN_00142d50(s32 angle); /* cosseno */
extern short FUN_00142d70(f32 x, f32 y);
extern void FUN_00109db0(Camera *c, s32 v);
extern void FUN_00109db8(Camera *c, s32 v);
extern void effect_place_with_shake(Camera *c, V3 *dir, f32 x, f32 y, f32 z);
extern s32 FUN_0031c488(void);
extern s32 screen_width(void);
extern s32 FUN_0019c1c8(s32 v);
extern void rect_draw(s32 x, s32 y, s32 w, s32 h, s32 z, u32 rgba);
extern void FUN_00109c30(Camera *c);
extern void FUN_00147c78(s32 a);
extern void FUN_00117160(s32 a, s32 b);
extern void FUN_00109ca8(Camera *c, s32 a, s32 b);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_add(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z);
}

static inline void v3_sub(V3 *r, const V3 *a, const V3 *b)
{
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_scale(V3 *r, const V3 *a, f32 k)
{
    r->x = a->x * k;
    r->y = a->y * k;
    r->z = a->z * k;
}

static inline void actor_forward(V3 *r, Actor *o)
{
    f32 sn = FUN_00142c98(o->angle);
    f32 cs = FUN_00142d50(o->angle);

    v3_set(r, sn, cs, 0.0f);
}

static inline const V3 *actor_position(Actor *o)
{
    return ((const V3 *(*)(void *))o->vt->position.func)((char *)o + o->vt->position.delta);
}

static inline f32 actor_height(Actor *o)
{
    return ((f32 (*)(void *))o->vt->height.func)((char *)o + o->vt->height.delta);
}

void FUN_0010e250(Camera *c)
{
    V3 p;
    V3 a;
    V3 b;
    V3 e;
    V3 d;
    V3 *ct;
    f32 s;

    c->t += c->step;
    if (c->t > 1.0f || c->actor == 0) {
        FUN_00109c30(c);
        FUN_00147c78(4);
        FUN_00117160(10, 0);
        FUN_00109ca8(c, 1, 0);
        return;
    }
    c->held += EE_CONST(1.0f / 60.0f);
    if (c->held > 1.0f)
        c->held = 1.0f;
    s = FUN_00141158(c->held, 0.0f, 1.0f, 0.0f, 0.0f);
    FUN_00109db8(c, FUN_001440e0(c->pitch1, c->pitch0, s, -1.0f, -1.0f));
    p = *actor_position(c->actor);
    p.z += actor_height(c->actor) * 0.5f + (f32)c->lift;
    actor_forward(&b, c->actor);
    v3_scale(&a, &b, c->radius);
    v3_add(&p, &p, &a);
    actor_forward(&a, c->actor);
    actor_forward(&e, c->actor);
    {
        s32 to = FUN_00142d70(a.y, e.x) + 0x3FFF;

        FUN_00109db0(c, (s32)((f32)c->angle + (f32)(to - c->angle) * c->held));
    }
    ct = &c->center;
    v3_sub(&d, &p, &c->center);
    v3_scale(&b, &d, c->held);
    v3_add(&a, &c->center, &b);
    D_006BC8F0 = a;
    effect_place_with_shake(c, 0, D_006BC8F0.x, D_006BC8F0.y, D_006BC8F0.z);
    if (FUN_0031c488() < 0x2D0) {
        s32 h = (s32)(c->held * 80.0f + 0.0f);

        rect_draw(0, 0, screen_width(), FUN_0019c1c8(h), 7, 0x80000000);
        rect_draw(0, FUN_0031c488() - FUN_0019c1c8(h), screen_width(), FUN_0031c488(), 7, 0x80000000);
    }
}
