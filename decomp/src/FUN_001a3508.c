#include "../include/function_names.h"
extern char D_003F7FE0[];
extern char D_004D5B28[];
extern char D_003D3470[];
extern void lib_sprintf(void *, void *, void *);
extern int FUN_00176b68(void *);
extern char *lump_get_entry(void *, void *, int);

char *FUN_001a3508(void)
{
  char buf[0x50];
  char *p;
  int i;
  lib_sprintf(buf, D_003F7FE0, D_004D5B28);
  if (!FUN_00176b68(buf))
    return 0;
  p = lump_get_entry(buf, D_003D3470, 1);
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
