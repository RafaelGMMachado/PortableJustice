typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
s32 FUN_00182110(s32);
void FUN_002cdbd0(void *, s32);
void FUN_002d4548(void *arg0)
{
  s32 temp_a0;
  s32 *new_var2;
  char *new_var;
  temp_a0 = *((s32 *) (((char *) arg0) + 0x494));
  if (temp_a0 != 0)
  {
    FUN_00182110(temp_a0);
  }
  *((s32 *) (((char *) arg0) + 0x514)) = 0;
  new_var2 = (s32 *) (((char *) arg0) + 0x504);
  new_var = ((char *) arg0) + 0x508;
  *((s32 *) new_var) = (s32) (*((s32 *) (((char *) arg0) + 0x504)));
  *new_var2 = 0xA;
  FUN_002cdbd0(arg0, 3);
}
