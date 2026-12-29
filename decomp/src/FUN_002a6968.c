#include "../include/function_names.h"
typedef signed char s8; typedef signed short s16; typedef signed int s32; typedef float f32;

typedef struct { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; V3 *(*fn)(void *); };
typedef struct Obj { struct VEnt *vt; } Obj;

asm(".extern D_003F9940, 1");
extern s8 D_003F9940;
extern s8 D_003F9941[];
extern s32 D_003FAC0C;

void face_sprite_add(V3 *p, f32 h, f32 i, s32 a, s32 b, s32 c, s32 d, s32 e, s16 f, s32 g);

void AltDimensionPortal_v24(Obj *self)
{
    V3 v;
    f32 r = 25000.0f;
    struct VEnt *e;

    if (D_003F9940 > 0) {
        r = 45000.0f;
    }
    if (D_003F9941[0] > 0) {
        r += 20000.0f;
    }
    e = &self->vt[1];
    v = *e->fn((char *)self + e->delta);
    v.z += 10.0f;
    face_sprite_add(&v, 20.0f, r, 0xFF, 0xA0, 0x6E, 0xFA, D_003FAC0C, 0, 0);
}
