#include "../include/function_names.h"
struct VEnt
{
  short delta;
  short index;
  void *(*fn)();
};
typedef struct V3
{
  int x;
  int y;
  int z;
} V3;
extern void FUN_0017e1f0(void *, void *, unsigned, void *, void *);
extern unsigned short lib_memset(void *, int, int);
extern void FUN_00259510(void *, void *);
extern void FUN_00142640(void *, void *, void *);
void FUN_00259670(void *arg0, unsigned arg1, V3 *arg2)
{
  void **temp_v0_2;
  void **temp_v0_4;
  void **temp_v0_5;
  void *temp_v0;
  void *temp_v0_3;
  void *temp_v1;
  void *temp_v1_2;
  void *temp_v1_3;
  void *temp_s0;
  char buf[0x30];
  temp_v0 = *((void **) (((char *) arg0) + 0x0));
  *arg2 = *((V3 *) ((struct VEnt *) temp_v0)[1].fn(((char *) arg0) + ((struct VEnt *) temp_v0)[1].delta));
  if (arg1 <= (0x20 - 1))
  {
    temp_v0_2 = *((void **) (((char *) arg0) + 0x0));
    temp_v0_3 = ((struct VEnt *) temp_v0_2)[39].fn(((char *) arg0) + ((struct VEnt *) temp_v0_2)[39].delta);
    temp_v1 = *((void **) temp_v0_3);
    temp_s0 = ((struct VEnt *) temp_v1)[2].fn(((char *) temp_v0_3) + ((struct VEnt *) temp_v1)[2].delta);
    temp_v0_4 = *((void **) (((char *) arg0) + 0x0));
    temp_v0_5 = ((struct VEnt *) temp_v0_4)[36].fn(((char *) arg0) + ((struct VEnt *) temp_v0_4)[36].delta);
    temp_v1_2 = *((void **) temp_v0_5);
    temp_v1_3 = ((struct VEnt *) temp_v1_2)[8].fn(((char *) temp_v0_5) + ((struct VEnt *) temp_v1_2)[8].delta);
    FUN_0017e1f0(temp_s0, ((struct VEnt *) (*((void **) temp_v1_3)))[11].fn(((char *) temp_v1_3) + ((struct VEnt *) (*((void **) temp_v1_3)))[11].delta), arg1, arg2, 0);
    lib_memset(buf, 0, 0x30);
    FUN_00259510(arg0, buf);
    FUN_00142640(arg2, buf, arg2);
  }
}
