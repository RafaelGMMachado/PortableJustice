#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));
struct VEnt { short delta; short index; void *(*fn)(); };
typedef struct Obj {
  char pad[0x1D0];
  s64 flags;
} Obj;
extern char D_003E3998[];
extern void *D_003F7D94;
extern void *FUN_001889d8(void *, void *, s32);
extern void *level_script_get(void);
extern void **FUN_00380ef8(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00106dc0(void *);
extern void FUN_00182110(void *);
extern void FUN_00278030(void *);

void Creature_v50(Obj *self)
{
  void *r;
  void **o;
  void *vt;
  self->flags = self->flags & ~0x26000;
  r = FUN_001889d8(self, D_003E3998, 0);
  if (r != 0)
  {
    D_003F7D94 = self;
    o = FUN_00380ef8(level_script_get());
    vt = *o;
    ((struct VEnt *) vt)[4].fn(((char *) o) + ((struct VEnt *) vt)[4].delta, r);
    D_003F7D94 = 0;
  }
  if (actor_get_flags(self) & 0x200000)
  {
    FUN_00188fd0(self, actor_get_flags(self) | 0x4000000);
    FUN_00106dc0((char *) self + 0xA8);
    FUN_00182110(self);
  }
  FUN_00278030(self);
}
