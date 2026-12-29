#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; void *(*fn)(); };
typedef struct V3 { s32 x; s32 y; s32 z; } V3;
typedef struct In { char pad[0x80]; f32 f80; f32 f84; } In;
typedef struct Self { char pad[4]; In *p4; s32 f8; } Self;
extern s16 anim_advance(void *, f32, void *, void *, void *);

void CreatureAnimation_v2(Self *self, void ***h, f32 t)
{
  V3 v;
  void **o;
  void *vt;
  In *in;
  f32 *p;
  if (t > 1.0f)
    t = 1.0f;
  if (t < 0.0f)
    t = 0.0f;
  o = *h;
  vt = *o;
  v = *((V3 *) ((struct VEnt *) vt)[1].fn(((char *) o) + ((struct VEnt *) vt)[1].delta));
  in = self->p4;
  self->f8 = anim_advance((char *) in + 0xA8, t, &v, (char *) in + 0x80, (char *) in + 0x88);
  p = &self->p4->f80;
  p[0] = p[0] * 60.0f;
  p[1] = p[1] * 60.0f;
}
