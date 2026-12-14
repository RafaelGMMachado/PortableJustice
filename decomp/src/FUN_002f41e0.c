typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
extern char D_003E8CC0[];
extern char D_003E8CD0[];
s32 FUN_002cae10(void *, s8 *);
extern u32 D_003F7278;
void FUN_002f41e0(void *arg0)
{
  u32 temp_a1;
  *((s32 *) (((char *) arg0) + 0x48C)) = 1;
  *((s32 *) (((char *) arg0) + 0x494)) = 0;
  if ((*((s32 *) (((char *) arg0) + 0x4B4))) == 0)
  {
    temp_a1 = (D_003F7278 * 0x19660D) + 0x3C6EF35F;
    D_003F7278 = temp_a1;
    if (((s32) (((u32) (temp_a1 >> 0x10)) % 100U)) < 0x1E)
    {
      FUN_002cae10(arg0, D_003E8CC0);
      *((s32 *) (((char *) arg0) + 0x4B4)) = (*((s32 *) (((char *) arg0) + 0x4C4)) = 1);
      return;
    }
  }
  *((s32 *) (((char *) arg0) + 0x4B4)) = 0;
  FUN_002cae10(arg0, D_003E8CD0);
  *((s32 *) (((char *) arg0) + 0x4C0)) = 0x12C;
}
