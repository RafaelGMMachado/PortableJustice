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
s32 handle_set(void *, volatile short);
void FUN_001e3798(void *arg0)
{
  int new_var;
  *((f32 *) (((char *) arg0) + 0x40)) = -1.0f;
  *((f32 *) (((char *) arg0) + 0x48)) = -1.0f;
  ;
  *((f32 *) (((char *) arg0) + 0x54)) = 0;
  *((f32 *) (((char *) arg0) + 0x58)) = 0;
  *((f32 *) (((char *) arg0) + 0x5C)) = 0;
  handle_set(arg0 + 0x2C, 0);
  *((f32 *) (((char *) arg0) + 0x44)) = -1.0f;
  *((f32 *) (((char *) arg0) + 0x4C)) = -1.0f;
  handle_set(arg0 + 0x30, 0);
  handle_set(arg0 + 0x34, 0);
  handle_set(arg0 + 0x38, 0);
  handle_set(arg0 + 0x3C, 0);
  list_free_all(arg0 + 0x24);
  list_free_all(arg0 + 0x28);
}
