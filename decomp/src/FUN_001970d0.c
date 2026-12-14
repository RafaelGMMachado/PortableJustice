typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
struct O
{
  u8 pad00[0x10];
  f32 value;
};
void FUN_001970d0(struct O *o, f32 x)
{
  struct O *new_var;
  f32 result;
  x = (x < 1.0f) ? (x) : (1.0f);
 do { result = 0.0f; result = (result < x) ? (x) : (result); } while (0);
  new_var = o;
  new_var->value = result;
}
