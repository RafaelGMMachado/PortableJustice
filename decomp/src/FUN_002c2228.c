typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct VEnt { short delta; short index; void *(*fn)(); };
typedef struct V3 { int x; int y; int z; } V3;
extern char D_005729E0[];
extern void FUN_00164ea8(V3 *, void *, void *, s32, s32, void *, s32, s32, f32);

void FUN_002c2228(void *arg0)
{
  V3 v;
  void **temp_v0_2;
  void *temp_v0;
  void *temp_v1;
  void *temp_v1_2;
  void *temp_v1_3;
  void *r1;
  temp_v0 = *((void **) (((char *) arg0) + 0x0));
  v = *((V3 *) ((struct VEnt *) temp_v0)[1].fn(((char *) arg0) + ((struct VEnt *) temp_v0)[1].delta));
  temp_v1 = *((void **) (((char *) arg0) + 0x0));
  r1 = ((struct VEnt *) temp_v1)[3].fn(((char *) arg0) + ((struct VEnt *) temp_v1)[3].delta);
  temp_v1_2 = *((void **) (((char *) arg0) + 0x0));
  temp_v0_2 = ((struct VEnt *) temp_v1_2)[39].fn(((char *) arg0) + ((struct VEnt *) temp_v1_2)[39].delta);
  temp_v1_3 = *((void **) temp_v0_2);
  FUN_00164ea8(&v, r1, ((struct VEnt *) temp_v1_3)[2].fn(((char *) temp_v0_2) + ((struct VEnt *) temp_v1_3)[2].delta), 0, 0x23, D_005729E0, 0, 0, 8.0f);
}
