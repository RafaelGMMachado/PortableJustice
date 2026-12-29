#include "../include/function_names.h"
struct V3 { float x, y, z; };
struct VEnt { short delta; short index; struct V3 *(*fn)(void *); };
typedef struct Self { struct VEnt *vt; } Self;
extern int D_003FAA5C;
void face_sprite_add(struct V3 *p, float h, float i, int a, int b, int c, int d, int e, short f, int g);

void Teleporter_v24(Self *self)
{
    struct V3 v = *self->vt[1].fn((char *)self + self->vt[1].delta);
    face_sprite_add(&v, 0.0f, 12000.0f, 255, 0, 0, 128, D_003FAA5C, 0, 2);
}
