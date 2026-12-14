struct V3__FUN_001bb488
{
  float x;
  float y;
  float z;
};
struct V4__FUN_001bb488
{
  float x;
  float y;
  float z;
  float w;
};
struct Hit__FUN_001bb488
{
  char pad[0x10];
  float f10;
};
void FUN_001bb270(void *, struct V4__FUN_001bb488 *, struct V4__FUN_001bb488 *, struct Hit__FUN_001bb488 **, int);
int FUN_001bb488(void *a0, struct V3__FUN_001bb488 *p, float *out, float r)
{
  struct Hit__FUN_001bb488 *hit;
  struct V3__FUN_001bb488 c;
  struct V4__FUN_001bb488 mx;
  struct V4__FUN_001bb488 mn;
  c = *p;
  mn.x = c.x - r - 1.0f;
  mn.y = c.y - r - 1.0f;
  mn.z = c.z - 1.0f;
  mx.x = c.x + r + 1.0f;
  mx.y = c.y + r + 1.0f;
  mx.z = c.z + 60.0f;
  FUN_001bb270(a0, &mn, &mx, &hit, 2);
  if (out)
  {
    if (hit)
      *out = hit->f10;
  }
  return hit != 0;
}
