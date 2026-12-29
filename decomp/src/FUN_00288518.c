#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));
struct VEnt { short delta; short index; void *(*fn)(); };
typedef struct In28 {
  char pad[8];
  f32 f8;
} In28;
typedef struct O28 {
  char pad[4];
  In28 *p4;
} O28;
extern s64 actor_get_flags(void *);
extern void FUN_00163408(f32, f32, void *, s32, s32, s32, s32, s32, s32);

void QueenBeeGoopShot_v6(O28 *self, s32 a1, void *obj, s32 a3, s32 a4)
{
  void **temp_v0_2;
  void *temp_v0;
  void *temp_v1;
  if ((actor_get_flags(obj) & (((s64) 0x8000) << 18)) == 0)
  {
    temp_v0 = *((void **) (((char *) obj) + 0x0));
    temp_v0_2 = ((struct VEnt *) temp_v0)[39].fn(((char *) obj) + ((struct VEnt *) temp_v0)[39].delta);
    temp_v1 = *((void **) temp_v0_2);
    ((struct VEnt *) temp_v1)[13].fn(((char *) temp_v0_2) + ((struct VEnt *) temp_v1)[13].delta, 0x2D00FF78);
  }
  FUN_00163408(self->p4->f8, self->p4->f8, obj, a1, 0, 0, a3, a4, 0);
}
