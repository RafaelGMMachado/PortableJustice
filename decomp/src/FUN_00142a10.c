typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef struct Quat { f32 x, y, z, w; } Quat;
extern f32 sqrtf(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);

void FUN_00142a10(Quat *q, s32 ang, f32 x, f32 y, f32 z)
{
  f32 inv;
  f32 c;
  f32 s;
  s32 h;
  h = ang << 16;
  inv = 1.0f / sqrtf(x * x + y * y + z * z);
  h = h >> 17;
  c = FUN_00142c98(h);
  s = FUN_00142d50(h);
  q->w = c;
  s = s * inv;
  q->x = s * x;
  q->y = s * y;
  q->z = s * z;
}
