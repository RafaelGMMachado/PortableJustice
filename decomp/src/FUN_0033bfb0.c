#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 delta; s16 index; void (*fn)(void *self, f32 x, f32 y); } VEnt;
typedef struct { f32 x, y; } V2;

typedef struct {
    char pad00[0x2C];
    /* 0x2C */ VEnt *vtbl;
    char pad30[0x30];
    /* 0x60 */ V2 pos;
    /* 0x68 */ V2 ctrl;
} Shape;

void FShape_v6(Shape *self, f32 x, f32 y)
{
    V2 start, p;
    f32 t, step;
    s32 i;
    VEnt *e;

    start.x = self->pos.x;
    start.y = self->pos.y;
    step = 0.2f;
    t = step;
    for (i = 0; i < 5; i++) {
        f32 u = 1.0f - t;
        f32 a = u * u, b = 2.0f * t * u, c = t * t;

        p.x = a * start.x + b * self->ctrl.x + c * x;
        p.y = a * start.y + b * self->ctrl.y + c * y;
        e = &self->vtbl[4];
        e->fn((char *)self + e->delta, p.x, p.y);
        t += step;
    }
}
