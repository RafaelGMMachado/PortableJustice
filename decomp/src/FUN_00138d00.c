/* Construtor do efeito de 25 cores (ver FUN_001390b8): sorteia, para cada uma, o vertice do
 * modelo, a cor inicial e o sentido de oscilacao. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Color { f32 r, g, b; } Color;
typedef struct H { void *p; } H;

typedef struct Self {
    s32 f0;
    H owner;            /* 0x004 */
    void *vt;           /* 0x008 */
    s32 fC;
    s32 f10;
    s32 vertex[25];     /* 0x014 */
    Color color[25];    /* 0x078 */
    s32 up_r[25];       /* 0x1A4 */
    s32 up_g[25];       /* 0x208 */
    s32 up_b[25];       /* 0x26C */
    s32 life;           /* 0x2D0 */
} Self;

typedef void *(*PtrFn)(void *);
typedef void (*FloatFn)(void *, f32);

extern struct { u32 seed; } D_003F7278;
extern char D_003B2998[];

extern void Effect_construct(Self *, Obj *);
extern s32 FUN_00180d48(void *);
extern void *handle_target(H *);

static inline u32 rnd(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

static inline f32 frnd(f32 a, f32 b)
{
    return (f32)(s32)rnd() * 0.000015258789f * (b - a) + a;
}

static inline void *vcall(void *o, s32 i)
{
    VEnt *e = &((Obj *)o)->vt[i];
    return ((PtrFn)e->fn)((char *)o + e->delta);
}

static inline void color_zero(Color *c)
{
    c->r = 0.0f;
    c->g = 0.0f;
    c->b = 0.0f;
}

Self *LoogieStuckOnYouEffect_construct(Self *self, Obj *actor, s32 a2, s32 a3, s32 life)
{
    s32 i;
    s32 count;

    Effect_construct(self, actor);
    self->fC = a2;
    self->f10 = a3;
    self->vt = D_003B2998;
    {
        Color *p = self->color;
        s32 n = 25 - 1;

        do {
            color_zero(p);
            n--;
            p++;
        } while (n != -1);
    }
    self->life = life;
    count = FUN_00180d48(vcall(vcall(actor, 39), 2));
    for (i = 0; i < 25; i++) {
        if (count > 0)
            self->vertex[i] = (s32)rnd() % count;
        self->color[i].r = frnd(0.55f, 0.4f);
        self->color[i].g = frnd(0.75f, 0.35f);
        self->color[i].b = frnd(0.65f, 0.3f);
        self->up_r[i] = rnd() % 100 < 50;
        self->up_g[i] = rnd() % 100 < 51;
        self->up_b[i] = rnd() % 100 < 50;
    }
    {
        Obj *o = vcall(handle_target(&self->owner), 42);
        VEnt *e = &o->vt[14];

        ((FloatFn)e->fn)((char *)o + e->delta, 0.5f);
    }
    return self;
}
