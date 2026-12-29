#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { void *vt; V3 pos; } Shape;

extern char D_003BC780[];
extern Shape *ISteering_construct_003941a8(Shape *);

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

Shape *CritterSteering_construct(Shape *self)
{
    ISteering_construct_003941a8(self);
    self->vt = D_003BC780;
    v3_set(&self->pos, -1.0f, -1.0f, -1.0f);
    return self;
}
