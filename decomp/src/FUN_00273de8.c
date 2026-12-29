#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef struct V3 { f32 x, y, z; } V3;
typedef struct In { char pad[0x80]; f32 f80; f32 f84; } In;
typedef struct Ob { char pad[4]; In *p4; } Ob;
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

static inline void v3set(V3 *r, f32 x, f32 y, f32 z) { r->x = x; r->y = y; r->z = z; }

V3 CreatureAnimation_v8(Ob *o, s16 ang)
{
  V3 v;
  V3 r;
  s32 a;
  f32 c, s;
  a = ang - 0x4000;
  v3set(&v, o->p4->f80, o->p4->f84, 0.0f);
  c = FUN_00142c98(a);
  s = FUN_00142d50(a);
  v3set(&r, -v.x * c + v.y * s, -v.x * s - v.y * c, 0.0f);
  v = r;
  return v;
}
