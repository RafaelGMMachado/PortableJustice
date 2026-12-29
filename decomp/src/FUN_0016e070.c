typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; void *(*fn)(); };
struct VEntI { short delta; short index; s32 (*fn)(); };
typedef struct Obj {
  char pad[0x518];
  f32 f518;
  char pad2[0x530 - 0x51C];
  s32 f530;
  char pad3[0x64C - 0x534];
  struct VEnt *vt;
} Obj;
extern void *D_003F7AE0;
extern char D_003CF2D0[];
extern u32 FUN_001712a0(void *);
extern Obj *FUN_001712a8(void *, u32);

Obj *FUN_0016e070(void)
{
  void *list;
  u32 i;
  Obj *o;
  list = D_003F7AE0;
  for (i = 0; i < FUN_001712a0(list); i++)
  {
    o = FUN_001712a8(list, i);
    if (o->f518 > 0.0f && o->vt[2].fn((char *) o + o->vt[2].delta) == D_003CF2D0 && ((struct VEntI *) o->vt)[6].fn((char *) o + o->vt[6].delta) == 2 && o->f530 == 0)
      return o;
  }
  return 0;
}
