#include "../include/function_names.h"
typedef float f32;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct Self {
    char p0[0x4D8];
    int f4D8;
    int f4DC;
    int f4E0;
    int f4E4;
    int f4E8;
} Self;

extern int D_003FAC0C;
extern void FUN_00259670(Self *, int, V3 *);
extern void face_sprite_add(V3 *p, f32 h, f32 i, int a, int b, int c, int d, int e, short f, int g);
extern void FUN_002e6b20(Self *);
extern void ScriptActor_v24(Self *);

static __inline__ void v3_zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

void boss_GorillaGrodd_v24(Self *self)
{
    V3 a;
    V3 b;
    V3 *p = &b;

    v3_zero(&a);
    v3_zero(&b);
    FUN_00259670(self, 0x14, p);
    FUN_00259670(self, 0x13, &a);
    face_sprite_add(&a, 5.0f, (f32)self->f4E8, self->f4D8, self->f4DC, self->f4E0, self->f4E4, D_003FAC0C, 0, 2);
    face_sprite_add(p, 5.0f, (f32)self->f4E8, self->f4D8, self->f4DC, self->f4E0, self->f4E4, D_003FAC0C, 0, 2);
    FUN_002e6b20(self);
    ScriptActor_v24(self);
}
