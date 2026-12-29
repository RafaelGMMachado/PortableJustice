#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
struct Obj__FUN_00388758
{
  void *vt;
};
extern char D_003BD678[];
struct Obj__FUN_00388758 *IAnimation_construct_00388758(struct Obj__FUN_00388758 *a0);
struct Obj__FUN_00388758 *CreatureAnimation_construct_003885b0(struct Obj__FUN_00388758 *arg0, void *arg1)
{
 do { } while (0);
  IAnimation_construct_00388758(arg0);
  arg0->vt = D_003BD678;
  *((s32 *) (((char *) arg0) + 0x4)) = (s32) (*((s32 *) (((char *) arg1) + 0x4)));
  *((s32 *) (((char *) arg0) + 0x8)) = (s32) (*((s32 *) (((char *) arg1) + 0x8)));
  return arg0;
}
