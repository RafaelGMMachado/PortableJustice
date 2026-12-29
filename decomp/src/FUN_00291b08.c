#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; void *(*fn)(); };
typedef struct V3 { s32 x; s32 y; s32 z; } V3;
typedef struct Obj {
  void *o0;
  void *f4;
  char pad8[8];
  void *f10;
  char pad14[0x144 - 0x14];
  void *f144;
  s32 f148;
} Obj;
asm(".extern D_003F9838, 4");
extern char D_003BEE28[];
extern char D_003BF768[];
extern char D_003E4778[];
extern char *D_003F9838;
extern void *lump_get_entry(char *, char *, s32);
extern void FUN_001a4640(void *, V3 *, f32);
extern void FUN_001a4038(void *);
extern void FUN_0017c7e8(void *);

void WhirlpoolEffect_destroy(Obj *self, s32 flags)
{
  V3 v;
  void *h;
  void *o;
  struct VEnt *vt;
  self->f10 = D_003BEE28;
  if (self->f148 == 0)
  {
    h = lump_get_entry(D_003E4778, D_003F9838, 1);
    o = self->o0;
    vt = *(struct VEnt **) o;
    v = *((V3 *) vt[1].fn(((char *) o) + vt[1].delta));
    FUN_001a4640(h, &v, 1.0f);
    FUN_001a4038(self->f144);
  }
  self->f10 = D_003BF768;
  FUN_0017c7e8(self->f4);
  if (flags & 1)
    FUN_0017c7e8(self);
}
