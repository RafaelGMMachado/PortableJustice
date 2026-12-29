#include "../include/function_names.h"
struct V3 { float x, y, z; };
struct VEnt { short delta; short index; struct V3 *(*fn)(void *); };
struct Obj
{
    struct VEnt *vt;
    char pad4[0x104];
    float f108;
    float f10C;
};
extern int D_003F736C;
extern int D_003FAA5C;
extern float lib_sinf(float);
void face_sprite_add(struct V3 *p, float h, float i, int a, int b, int c, int d, int e, short f, int g);

#ifdef __mips__
static __inline__ float fab(float x) { float y; asm("abs.s %0,%1" : "=f"(y) : "f"(x)); return y; }
#else
static __inline__ float fab(float x) { float y; y = __builtin_fabsf(x); return y; }
#endif

void boss_WMLeaderFusionGenerator_v24(struct Obj *self)
{
    float r = 0.5f;
    struct V3 v;
    struct VEnt *e;

    if (self->f108 > 0.0f) {
        r = self->f10C * fab(lib_sinf(self->f108 * (float)D_003F736C)) * r;
    }
    e = &self->vt[1];
    v = *e->fn((char *)self + e->delta);
    face_sprite_add(&v, 10.0f, r * 50000.0f + 50000.0f, 0x40, 0x80, 0xC8, 0xFF, D_003FAA5C, 0, 6);
}
