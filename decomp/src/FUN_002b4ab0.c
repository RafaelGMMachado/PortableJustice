/* Construtor de um efeito com luz pontual: le cor e alcance da configuracao e registra o no de
   luz. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Color {
    s16 r, g, b, a;
} Color;

typedef struct Light {
    struct Light *next;
    struct Light *prev;
    u8 f8;
    u8 f9;
    Color cur;          /* 0x0A */
    Color base;         /* 0x12 */
    f32 range;          /* 0x1C */
    f32 inv;            /* 0x20 */
    f32 base_range;     /* 0x24 */
    f32 base_inv;       /* 0x28 */
    s32 f2C;
    V3 pos;             /* 0x30 */
} Light;

typedef struct Self {
    void *vt;
    char pad4[0x54];
    Light *light;       /* 0x58 */
} Self;

extern char D_003C0328[];
extern char D_003E5BA8[];
extern char D_003F9988[];
extern char D_003F9990[];
extern char D_003F99C0[];
extern char D_003F99D8[];

extern void GameObject_construct_00188550(void *, void *, V3 *, s32);
extern s32 FUN_00185330(void *, void *, s32);
extern f32 FUN_00185458(void *, void *, s32);
extern void *FUN_0017c778(u32);
extern void FUN_00173128(Light *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);

static inline void v3_zero(V3 *v)
{
    v->x = 0.0f; v->y = 0.0f; v->z = 0.0f;
}

static inline Light *light_init(Light *l, V3 pos, f32 range, s32 r, s32 g, s32 b, s32 a)
{
    f32 inv;

    inv = 1.0f / (range * range);

    v3_zero(&l->pos);
    *&l->f9 = 0;
    *&l->pos = pos;
    l->inv = inv;
    *&l->base_range = range;
    l->cur.r = r;
    l->cur.g = g;
    l->cur.b = b;
    l->cur.a = a;
    l->f2C = 0;
    l->f8 = 0;
    l->next = 0;
    *&l->base_inv = inv;
    l->base.r = r;
    l->base.g = g;
    l->base.b = b;
    l->base.a = a;
    l->range = range;

    /* asm vazio: iguala a prioridade dos stores acima no sched1 do EE */
    asm("" : "=m"(*l) : "m"(*l));
    l->prev = 0;
    FUN_00173128(l);
    return l;
}

Self *LightObject_construct(Self *self, BYREF_PARAM(V3, pos), void *cfg)
{ BYREF_LOCAL(V3, pos)
    s16 r;
    s16 g;
    s16 b;
    f32 range;
    Light *l;

    GameObject_construct_00188550(self, D_003E5BA8, &pos, 0);
    self->vt = D_003C0328;
    r = FUN_00185330(cfg, D_003F9990, 0);
    g = FUN_00185330(cfg, D_003F99D8, 0);
    b = FUN_00185330(cfg, D_003F9988, 0);
    range = FUN_00185458(cfg, D_003F99C0, 0);
    l = FUN_0017c778(0x3C);
    self->light = light_init(l, pos, range, r, g, b, 0x7F);
    FUN_00188fd0(self, actor_get_flags(self) | 0x200);
    return self;
}
