typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
s32 FUN_003863a0(u8 **arg0, s8 *arg1)
{
  s8 *temp_a2;
  s8 *var_a1;
  u8 var_v1;
  var_a1 = arg1;
  temp_a2 = var_a1;
  var_v1 = (u8) (*var_a1);
  if ((*var_a1) != 0)
  {
    do
    {
      var_a1 += 1;
      *(*arg0) = var_v1;
      *arg0 += 1;
      var_v1 = (var_v1 = (u8) (*var_a1));
    }
    while ((*var_a1) != 0);
  }
  *(*arg0) = 0;
  *arg0 += 1;
  return (var_a1 - temp_a2) + 1;
}
