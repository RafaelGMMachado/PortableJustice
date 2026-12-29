/* FUN_002b9f38: direcao (+0x10C,+0x110) girada pelo angulo menos 90 graus e invertida. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef short s16; typedef int s32; typedef unsigned char u8; typedef float f32;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct In { u8 pad[0x10C]; f32 x; f32 y; } In;
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

static inline void v3set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }

V3 StandardAnimation_v8(In *o, s16 ang)
{
    V3 v;
    V3 r;
    s32 a;
    f32 c, s;

    a = ang - 0x4000;
    v3set(&v, o->x, o->y, 0.0f);
    c = FUN_00142c98(a);
    s = FUN_00142d50(a);
    v3set(&r, -v.x * c + v.y * s, -v.x * s - v.y * c, 0.0f);
    v = r;
    return v;
}
