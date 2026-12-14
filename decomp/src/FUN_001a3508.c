extern char D_003F7FE0[];
extern char D_004D5B28[];
extern char D_003D3470[];
extern void FUN_00375cc8(void *, void *, void *);
extern int FUN_00176b68(void *);
extern char *FUN_00176f38(void *, void *, int);

char *FUN_001a3508(void)
{
  char buf[0x50];
  char *p;
  int i;
  FUN_00375cc8(buf, D_003F7FE0, D_004D5B28);
  if (!FUN_00176b68(buf))
    return 0;
  p = FUN_00176f38(buf, D_003D3470, 1);
  i = 0;
  if (*p > 0)
  {
    do
    {
      i++;
    } while (i < p[i * 0x50]);
  }
  return p;
}
