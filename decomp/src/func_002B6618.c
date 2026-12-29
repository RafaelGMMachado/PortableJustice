#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef struct Slot { s32 a; s32 b; } Slot;
typedef struct Obj {
  char pad[8];
  Slot s[16];
  s8 f88;
  s8 f89;
} Obj;
typedef struct P3 { f32 x, y, z; } P3;

void StandardSteering_v6(Obj *o, P3 *src, s32 count)
{
  s32 n;
  s32 i;
  o->f89 = 0;
  o->f88 = 0;
  n = count;
  if (n > 16)
    n = 16;
  if (count > 0)
  {
    for (i = 0; i < n; i++)
    {
      o->s[i].a = (s32) (src[i].x + 0.5f);
      o->s[i].b = (s32) (src[i].y + 0.5f);
    }
    for (i = n; i < 16; i++)
    {
      o->s[i].b = -1;
      o->s[i].a = -1;
    }
    return;
  }
  o->s[0].a = -1;
  o->s[0].b = -1;
}
