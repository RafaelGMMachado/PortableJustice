typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
#ifdef __mips__
extern s32 FUN_0012ef80(void *, s32, s32, f32, f32, s32);
#else
extern s32 FUN_0012ef80(void *, s32, s32, s32, f32, f32);
#endif

void FUN_0012f060(void *self, s32 b, s32 flag)
{
#ifdef __mips__
  FUN_0012ef80(self, 0, b, 2.0f, 5.0f, 4);
#else
  FUN_0012ef80(self, 0, b, 4, 2.0f, 5.0f);
#endif
#ifdef __mips__
  FUN_0012ef80(self, 1, b, 2.0f, 5.0f, 4);
#else
  FUN_0012ef80(self, 1, b, 4, 2.0f, 5.0f);
#endif
  if (flag != 0)
  {
#ifdef __mips__
    FUN_0012ef80(self, 2, b, 2.0f, 5.0f, 4);
#else
    FUN_0012ef80(self, 2, b, 4, 2.0f, 5.0f);
#endif
#ifdef __mips__
    FUN_0012ef80(self, 3, b, 2.0f, 5.0f, 4);
#else
    FUN_0012ef80(self, 3, b, 4, 2.0f, 5.0f);
#endif
  }
}
