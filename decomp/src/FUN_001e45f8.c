typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
void FUN_001e45f8(void *arg0)
{
  short new_var;
  new_var = (*((u32 *) (((char *) arg0) + 0x24))) & 0xF;
  *((u32 *) (((char *) arg0) + 0x24)) = (s32) ((((((s32) (*((u32 *) (((char *) arg0) - -0x24)))) & (~0xF)) | (new_var | 2)) & (~0x70)) | 0x30);
  if (1)
  {
  }
}
