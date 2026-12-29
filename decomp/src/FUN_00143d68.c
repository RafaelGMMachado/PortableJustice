typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef struct Q { f32 x, y, z, w; } Q;
typedef struct M { f32 m[12]; } M;

void FUN_00143d68(M *out, Q *q)
{
  f32 x, y, z, w, s, xs, ys, zs, wx, wy, wz, xx, xy, xz, yy, yz, zz;
  x = q->x;
  y = q->y;
  z = q->z;
  w = q->w;
  out->m[11] = 0;
  out->m[9] = 0;
  out->m[10] = 0;
  s = 2.0f / (x * x + y * y + z * z + w * w);
  xs = x * s;
  ys = y * s;
  zs = z * s;
  wx = w * xs;
  wy = w * ys;
  wz = w * zs;
  xx = x * xs;
  xy = x * ys;
  xz = x * zs;
  yy = y * ys;
  yz = y * zs;
  zz = z * zs;
  out->m[0] = 1.0f - (yy + zz);
  out->m[1] = xy + wz;
  out->m[2] = xz - wy;
  out->m[3] = xy - wz;
  out->m[4] = 1.0f - (xx + zz);
  out->m[5] = yz + wx;
  out->m[6] = xz + wy;
  out->m[7] = yz - wx;
  out->m[8] = 1.0f - (xx + yy);
}
