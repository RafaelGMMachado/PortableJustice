#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
struct H__FUN_0025a200
{
  char p[12];
  char *w;
};
typedef struct H__FUN_0025a200 H__FUN_0025a200;
void handle_set(H__FUN_0025a200 **a0, char *a1);
void *FUN_00388a48(void *arg0)
{
  u8 *base;
  u8 *temp_v0;
  base = (u8 *) arg0;
  *((s32 *) (base + 0x00)) = 0;
  handle_set((H__FUN_0025a200 **) base, 0);
  temp_v0 = base + 0x04;
  *((s32 *) (base + 0x04)) = 0;
  *((s32 *) (temp_v0 + 0x08)) = (*((s32 *) (temp_v0 + 0x04)) = 0);
  *((s32 *) (base + 0x10)) = 0;
  handle_set((H__FUN_0025a200 **) (base + 0x10), 0);
  return base;
}
