#include "../include/function_names.h"
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
s32 FUN_00181df0(s32);
s32 GameObject_v22(s32);
#ifdef __mips__
s32 actor_get_flags(s32);
#else
long long actor_get_flags(s32); /* 64 bits: a metade de cima também volta para as marcas */
#endif
#ifdef __mips__
s32 FUN_00188fd0(s32, s32);
#else
s32 FUN_00188fd0(s32, long long);
#endif
void CritterActor_v22(s32 arg0)
{
#ifdef __mips__
  s32 new_var;
#else
  long long new_var;
#endif
  GameObject_v22(arg0);
 new_var = actor_get_flags(arg0); do { } while (0);
  FUN_00188fd0(arg0, new_var | 0x200200);
  FUN_00181df0(arg0);
}
