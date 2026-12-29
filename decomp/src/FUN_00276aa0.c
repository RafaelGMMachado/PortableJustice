#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));
struct VEnt { short delta; short index; void *(*fn)(); };
struct VEntI { short delta; short index; s32 (*fn)(); };
typedef struct Obj {
  void *vt;
  char pad[0x1D0 - 4];
  s64 flags;
  char pad2[0x1E0 - 0x1D8];
  f32 f1e0;
  f32 f1e4;
  char pad3[0x201 - 0x1E8];
  u8 f201;
} Obj;

s32 Creature_v28(Obj *self, s32 *out)
{
  s32 *start;
  void *vt;
  void **o;
  void *vt2;
  s32 x;
  s64 fl;
  start = out;
  vt = self->vt;
  o = ((struct VEnt *) vt)[39].fn(((char *) self) + ((struct VEnt *) vt)[39].delta);
  vt2 = *o;
  *out++ = ((struct VEntI *) vt2)[8].fn(((char *) o) + ((struct VEnt *) vt2)[8].delta);
  *(f32 *) out++ = self->f1e0 / self->f1e4;
  fl = self->flags;
  x = 1;
  if ((fl & 0x8000) == 0)
    x = 0;
  if (fl & 0x200000)
    x |= 2;
  if (fl & 0x2000)
    x |= 4;
  if (fl & 0x4000)
    x |= 8;
  if (self->f201 & 1)
    x |= 0x20;
  *out++ = x;
  return (char *) out - (char *) start;
}
