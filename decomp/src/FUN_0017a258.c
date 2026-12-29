typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
extern char D_005CDF80[];
extern char D_005CDF90[];
void FUN_0017a258(void)
{
  int new_var;
  s32 i;
  s32 j;
  s32 off;
  char *new_var2;
  i = 0;
  j = 0;
  do
  {
    new_var = 2;
    do
    {
      new_var2 = D_005CDF90;
      off = (j * 4) + (i * 8);
      *((s32 *) (new_var2 + off)) = 0;
      *((s32 *) (D_005CDF80 + off)) = -1;
      j += 1;
    }
    while (j < new_var);
    i += 1;
    j = 0;
  }
  while (i < 2);
}
