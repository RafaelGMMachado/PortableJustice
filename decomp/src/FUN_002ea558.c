#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
s32 list_free_all(void *);
s32 handle_target(void *);
s32 FUN_002acab8(s32);
void FUN_002cb4d0(void *);
void FUN_002ea558(void *arg0)
{
  s32 *new_var;
  *((s32 *) (((char *) arg0) + 0x4E4)) = 0;
  *((s32 *) (((char *) arg0) + 0x494)) = 0;
  *((s32 *) (((char *) arg0) + 0x4BC)) = 0;
  *((s32 *) (((char *) arg0) + 0x4B0)) = (s32) (*((s32 *) (((char *) arg0) + 0x4AC)));
  *((s32 *) (((char *) arg0) + 0x4AC)) = 0xC;
  FUN_002cb4d0(arg0);
  new_var = (s32 *) (((char *) arg0) + 0x504);
  if ((*new_var) != 0)
  {
    FUN_002acab8(handle_target(arg0 + 0x504));
  }
  list_free_all(arg0 + 0x508);
}
