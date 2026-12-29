#include "../include/function_names.h"
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[4][3]; } Mat43;
typedef struct { u32 buttons; f32 lx, ly, rx, ry; } Pad;
typedef struct Camera Camera;

extern Pad D_005ECA28[];
extern Mat43 D_006BC800;
extern V3 D_006BC8F0;

s32 FUN_0010a5f0(Camera *c);
s32 FUN_0010a5e8(Camera *c);
void FUN_00109db8(Camera *c, s32 a);
void FUN_00109db0(Camera *c, s32 a);
void effect_place_with_shake(Camera *c, void *p, f32 x, f32 y, f32 z);

#define ROUND(v) ((v) >= 0.0f ? (s32)((v) + 0.5f) : (s32)((v) - 0.5f))

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }

void FUN_0010b608(Camera *cam) {
    V3 v;
    f32 ry, ly, rx, lx;
    u32 b;
    s32 i = 1;

    v3_set(&v, 0.0f, 0.0f, 0.0f);
    {
        Pad *p = D_005ECA28;
        rx = p[1].rx; lx = p[1].lx; ry = p[1].ry; ly = p[1].ly;
    }
    FUN_00109db8(cam, ROUND((f32)FUN_0010a5f0(cam) - ry * 180.0f * 0.75f));
    FUN_00109db0(cam, ROUND((f32)FUN_0010a5e8(cam) + rx * 180.0f));
    v3_set(&v,
           D_006BC800.m[0][2] * -ly * 12.0f + D_006BC800.m[0][0] * lx * 12.0f * 0.5f,
           D_006BC800.m[1][2] * -ly * 12.0f + D_006BC800.m[1][0] * lx * 12.0f * 0.5f,
           0.0f);
    b = D_005ECA28[i].buttons;
    if (b & 0x4000) {
        v.z = -1.5f;
    } else if (b & 0x1000) {
        v.z = 1.5f;
    }
    effect_place_with_shake(cam, 0, D_006BC8F0.x + v.x, D_006BC8F0.y + v.y, D_006BC8F0.z + v.z);
}
