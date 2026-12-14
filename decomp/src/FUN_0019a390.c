
asm(".extern D_003FB000, 4");


typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
struct FUN_0019a390_Entry
{
  u8 pad00[0x14];
  s8 unk14;
  u8 pad15[0x1F];
};
extern struct FUN_0019a390_Entry D_006D05A0[];
extern s32 D_003FB000;
s32 FUN_0019a390(void)
{
  struct FUN_0019a390_Entry *new_var;
  s32 var_a0;
  struct FUN_0019a390_Entry *new_var2;
  s8 new_var3;
  var_a0 = 0;
  do
  {
    new_var = D_006D05A0;
    new_var2 = &new_var[var_a0];
    new_var3 = (*new_var2).unk14;
    if (new_var3 != 0)
    {
      if (new_var3 || var_a0)
      {
        return 1;
      }
      else
      {
        return 1;
      }
    }
  }
  while ((++var_a0) < 6);
  return D_003FB000;
}
