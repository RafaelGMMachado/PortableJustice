/* EffectWhirlpool: construtor; 60 aneis com raio e altura crescentes e angulo sorteado.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Mtx { f32 m[9]; V3 pos; } Mtx;
typedef struct Ring { f32 radius; f32 height; s16 angle; } Ring;
typedef struct Pose { s32 a; s32 b; Mtx m; } Pose;
typedef struct Whirlpool {
    s32 f0;
    s32 f4;
    const void *vt; /* 0x008 */
    u8 flags;       /* 0x00C */
    s32 f10;        /* 0x010 */
    s32 f14;        /* 0x014 */
    s32 f18;        /* 0x018 */
    Ring rings[60]; /* 0x01C */
    Pose pose;      /* 0x2EC */
    void *target;   /* 0x324: handle */
    s32 end;        /* 0x328 */
    s32 f32C;       /* 0x32C */
    f32 step;       /* 0x330 */
    s32 f334;       /* 0x334 */
} Whirlpool;

extern char D_003B2D30[];
extern struct { s32 v; } D_003F736C;
extern struct { u32 s; } D_003F7278;
extern Whirlpool *Effect_construct(Whirlpool *, void *);
extern void *lib_memset(void *, s32, u32);
extern void FUN_00383760(Pose *, V3 *, V3 *);
extern void handle_set(void **, void *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void ring_init(Ring *r)
{
    r->radius = 1.0f;
    r->height = 0;
    r->angle = 0;
}

static inline void pose_init(Pose *p)
{
    V3 a;
    V3 b;

    p->a = 0;
    p->b = 0;
    lib_memset(&p->m, 0, sizeof(Mtx));
    v3_set(&a, 0.0f, 0.0f, 0.0f);
    v3_set(&b, 0.0f, 1.0f, 0.0f);
    FUN_00383760(p, &a, &b);
}

static inline void h_init(void **h)
{
    *h = 0;
    handle_set(h, 0);
}

static inline u32 rnd(void)
{
    D_003F7278.s = D_003F7278.s * 0x19660D + 0x3C6EF35F;
    return D_003F7278.s >> 16;
}

Whirlpool *EffectWhirlpool_construct(Whirlpool *self, void *actor, void *target, s32 time, s32 a4, f32 speed,
                        s32 a5, s32 a6, s32 a7, s32 a8)
{
    s32 i;
    f32 radius;
    f32 height;

    Effect_construct(self, actor);
    self->vt = D_003B2D30;
    self->flags |= 1;
    {
        Ring *r = self->rings;
        s32 n = 59;

        do {
            ring_init(r);
            r++;
            n--;
        } while (n != -1);
    }
    pose_init(&self->pose);
    h_init(&self->target);
    self->end = D_003F736C.v + time;
    self->f32C = a4;
    self->step = speed * (1.0f / 60.0f);
    self->f334 = a8;
    self->f10 = a5;
    self->f14 = a6;
    self->f18 = a7;
    height = 0.0f;
    radius = 5.0f;
    for (i = 0; i < 60; i += 2) {
        self->rings[i].radius = radius;
        self->rings[i].height = height;
        self->rings[i].angle = rnd();
        self->rings[i + 1].radius = radius;
        self->rings[i + 1].height = height;
        radius += 1.5f;
        height += 3.0f;
        self->rings[i + 1].angle = rnd();
    }
    handle_set(&self->target, target);
    return self;
}
