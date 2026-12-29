#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
struct Mover
{
  char *vt;
  s32 w[3];
  f32 f;
  s8 b;
};
extern char D_003C3710[];
extern f32 D_003F737C;
void IExternalForce_construct_00395618(void *);
struct Mover *StandardExternalForce_construct_002b6ba8(struct Mover *o)
{
  s32 *words;
  IExternalForce_construct_00395618(o);
  o->w[0] = 0;
  o->vt = D_003C3710;
  words = o->w;
  words[2] = (words[1] = 0);
  o->f = (-D_003F737C) / 60.0f;
  o->b = 0;
  return o;
}
