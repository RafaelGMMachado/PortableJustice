/* FUN_00123fb8: construtor de EffectPowSprite. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

/* Entrada de vtable do g++ 2.95. */
typedef struct VEnt {
    s16 d;
    s16 i;
    void *f;
} VEnt;
typedef struct V3 {
    f32 x, y, z;
} V3;
/* EffectPowSprite: figura que cresce, gira e muda de cor entre dois valores. */
typedef struct PowSprite {
    s32 f0;
    s32 owner;   /* 0x04 */
    VEnt *vt;    /* 0x08 */
    s32 tex;     /* 0x0C */
    V3 pos;      /* 0x10 */
    f32 size0;   /* 0x1C: tamanho no começo, */
    f32 size1;   /* 0x20: em um terço */
    f32 size2;   /* 0x24: e no fim */
    s32 angle0;  /* 0x28 */
    s32 angle1;  /* 0x2C */
    u32 color0;  /* 0x30: RGBA */
    u32 color1;  /* 0x34 */
    s32 age;     /* 0x38 */
    s32 life;    /* 0x3C */
} PowSprite;

extern VEnt D_003B4DB8[];

extern PowSprite *Effect_construct(PowSprite *self, void *owner);

PowSprite *EffectPowSprite_construct(PowSprite *self, void *owner, s32 tex, BYREF_PARAM(V3, pos), s32 life, f32 size0, f32 size1, f32 size2,
                        s32 angle0, s32 angle1, u32 color0, u32 color1)
{ BYREF_LOCAL(V3, pos)
    Effect_construct(self, owner);
    self->vt = D_003B4DB8;
    self->tex = tex;
    self->pos = pos;
    self->size0 = size0;
    self->size1 = size1;
    self->size2 = size2;
    self->angle0 = angle0;
    self->angle1 = angle1;
    self->color0 = color0;
    self->color1 = color1;
    self->life = life;
    self->age = 0;
    return self;
}
