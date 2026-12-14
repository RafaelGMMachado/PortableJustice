asm(".extern D_003F7E98, 4");

typedef struct Slot
{
  char buf[0x1000];
  float mtx[12];
  int id;
  int state;
} Slot;
extern Slot D_005F4558[16];
extern int D_003F7E98;
extern void FUN_00140fb0(float *m);
int FUN_0018ac88(void)
{
  int i;
  for (i = 0; i < 16; i++)
  {
    if (D_005F4558[i].id == 0)
    {
      break;
    }
  }
  if (i == 16)
  {
    return 0;
  }
  D_005F4558[i].id = (D_003F7E98++ << 8) | i;
  FUN_00140fb0(D_005F4558[i].mtx);
  D_005F4558[i].state = 0;
  return D_005F4558[i].id;
}
