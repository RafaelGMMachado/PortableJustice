typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
struct FUN_0018a808_Entry
{
  u32 pad00;
  s32 unk4;
  u8 pad08[0x30];
};
extern struct FUN_0018a808_Entry D_005ECA50[];
s32 FUN_0018a808(void)
{
  s32 new_var;
  s32 var_a2;
  s32 var_a3;
  int new_var2;
  new_var2 = 1;
  var_a3 = 0;
  var_a2 = 0;
  do
  {
    var_a3 = (D_005ECA50[var_a2].unk4 != 0) ? (var_a3 + new_var2) : (var_a3);
    var_a2 += 1;
  }
  while (var_a2 < 2);
  return new_var = var_a3;
}
