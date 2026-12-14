typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
extern volatile unsigned char D_003FB1C9;
extern volatile unsigned char D_003FB1C8;
void FUN_001cce40(int a)
{
  unsigned char old_value;
  int new_var;
  new_var = D_003FB1C9;
  old_value = new_var;
  D_003FB1C8 = old_value;
  new_var = old_value ^ 1;
  D_003FB1C9 = new_var;
}
