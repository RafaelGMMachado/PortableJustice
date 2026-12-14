asm(".extern D_003F7584, 4");
asm(".extern D_003F7588, 4");

extern int D_003F7580;
extern int D_003F7584;
extern int D_003F7588;

int FUN_0016d0b8(int arg0)
{
  switch (arg0)
  {
  case 1:
    return D_003F7584;
  case 2:
    return D_003F7580;
  case 0:
  default:
    return D_003F7588;
  }
}
