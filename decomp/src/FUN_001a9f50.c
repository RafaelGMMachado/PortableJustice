typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
struct FUN_001a9f50_Object
{
  u8 pad00[0x70];
  s16 offset;
  u8 pad72[0x02];
  void (*method)(void *, s32);
};
struct FUN_001a9f50_Context
{
  struct FUN_001a9f50_Object *object;
};
extern struct FUN_001a9f50_Context *FUN_0038c868(void);
s32 FUN_001a9f50(void *arg0, s32 *arg1)
{
  s32 temp_s0;
  struct FUN_001a9f50_Context *temp_v0;
  struct FUN_001a9f50_Object *temp_v1;
  s16 offset;
  void (*method)(void *, s32);
  temp_s0 = *arg1;

  temp_v0 = FUN_0038c868();
  temp_v1 = temp_v0->object;
  offset = temp_v1->offset;
  method = temp_v1->method;
  method(((u8 *) temp_v0) + offset, temp_s0);
  return 1;
}
