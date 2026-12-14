
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
struct PoolSlot
{
  void *key;
  void *link;
  s32 unk08;
  f32 scale;
  f32 unk10;
  s32 unk14;
  s32 unk18;
  u16 flags1C;
  u16 unk1E;
};
struct Pool
{
  s32 unk00;
  s8 count;
  s8 max;
  u16 flags;
  struct PoolSlot slots[1];
};
struct PoolSlot *FUN_00106a88(f32 dt, struct Pool *pool, void *key, s32 flags)
{
  struct PoolSlot *s;
  void *link;
  int new_var;
  register s32 n asm("$7");
  f32 scale;
  pool = pool;
  if (key == 0)
  {
    return 0;
  }
  new_var = 0;
  n = pool->count;
  if (n >= pool->max)
  {
    n--;
    link = pool->slots[n].link;
    if (link != new_var)
    {
      ((s32 *) link)[5] = 0;
      pool->slots[n].link = 0;
    }
  }
  if (n == 0)
  {
    dt = 0.0f;
  }
  pool->count = n + 1;
  pool->flags |= flags;
  s = &pool->slots[n];
  s->key = key;
  link = s->link;
  s->unk18 = 0;
  s->unk1E = 0;
  if (link != 0)
  {
    ((s32 *) link)[5] = 0;
    s->link = 0;
  }
  s->flags1C = flags;
  s->unk08 = 0;
  if (dt < 0.016666668f)
  {
    scale = 1.0f;
  }
  else
    if (n || s)
  {
    scale = 1.0f / (dt * 60.0f);
  }
  else
  {
    scale = 1.0f / (dt * 60.0f);
  }
  s->scale = scale;
  s->unk10 = 1.0f;
  s->unk14 = 0;
  return s;
}
