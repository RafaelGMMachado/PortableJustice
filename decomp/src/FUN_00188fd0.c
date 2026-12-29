
typedef unsigned int u64 __attribute__((mode(DI)));
typedef unsigned int u32;
typedef int s32;
typedef struct Obj
{
  char pad[80];
  u64 f50;
} Obj;
void FUN_00181ce8(Obj *o);
void FUN_00181d58(Obj *a0);
void FUN_00181df0(Obj *a0);
void FUN_00181e88(Obj *a0);
void FUN_00182558(Obj *a0);
void FUN_00196008(Obj *a0);
void FUN_00188fd0(Obj *o, u64 flags)
{
  u64 old;
  flags &= ~0x100;
  old = o->f50;
  flags = (old & 0x100) ? (flags | 0x100) : (flags);
  if (flags & 0xF0)
  {
    if ((flags & 0x10) && (!(old & 0x10)))
    {
      FUN_00181ce8(o);
      flags &= ~0xF0; flags |= 0x10;
    }
    else
      if ((flags & 0x20) && (!(old & 0x20)))
    {
      FUN_00181d58(o);
      flags &= ~0xF0; flags |= 0x20;
    }
    else
      if ((flags & 0x40) && (!(old & 0x40)))
    {
 do { FUN_00181df0(o); } while (0);
      flags &= ~0xF0; flags |= 0x40;
    }
    else
      if ((flags & 0x80) && (!(old & 0x80)))
    {
      FUN_00181e88(o);
      flags &= ~0xF0; flags |= 0x80;
    }
  }
  if (flags & 0x2200)
  {
    FUN_00196008(o);
  }
  if ((o->f50 & 0x2000) && (!(flags & 0x2000)))
  {
    FUN_00196008(o);
  }
  if ((o->f50 & 0x10000) && (!(flags & 0x10000)))
  {
    FUN_00196008(o);
  }
  if ((flags & ((u64)0x200000000)) && (!(old & ((u64)0x200000000))))
  {
    o->f50 &= ~((u64)0x1E00000000);
    flags &= ~((u64)0x1E00000000); flags |= ((u64)0x200000000);
  }
  else
    if ((flags & ((u64)0x400000000)) && (!(old & ((u64)0x400000000))))
  {
    o->f50 &= ~((u64)0x1E00000000);
    flags &= ~((u64)0x1E00000000); flags |= ((u64)0x400000000);
  }
  else
    if ((flags & ((u64)0x800000000)) && (!(old & ((u64)0x800000000))))
  {
    o->f50 &= ~((u64)0x1E00000000);
    flags &= ~((u64)0x1E00000000); flags |= ((u64)0x800000000);
  }
  else
    if ((flags & ((u64)0x1000000000)) && (!(old & ((u64)0x1000000000))))
  {
    o->f50 &= ~((u64)0x1E00000000);
    flags &= ~((u64)0x1E00000000); flags |= ((u64)0x1000000000);
  }
  o->f50 = flags;
  if (!(flags & ((u64)0x1E00000000)))
  {
    o->f50 = flags | ((u64)0x200000000);
  }
  if (!(old & 0x8000))
  {
    if (o->f50 & 0x8000)
    {
      FUN_00182558(o);
      FUN_00196008(o);
    }
  }
  else
    if (!(o->f50 & 0x8000))
  {
    FUN_00182558(o);
  }
}
