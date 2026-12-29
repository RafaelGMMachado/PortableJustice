#include "../include/function_names.h"
extern char D_003B6EB0[];
extern char D_003F7DE0[];
extern int FUN_001889d8(void *, void *, int);
extern void FUN_00183f70(void *, int);
extern void list_free_all(void *);
extern void FUN_0017b3b0(void *);
void GameObject_destroy(char *self, int flags)
{
  int i;
  *((char **) self) = D_003B6EB0;
  i = 0;
  while (FUN_001889d8(self, D_003F7DE0, i) != 0)
  {
    int t = i;
    FUN_00183f70(self, FUN_001889d8(self, D_003F7DE0, t));
    i++;
  }

  list_free_all(self + 0x28);
  list_free_all(self + 0x24);
  list_free_all(self + 0x20);
  if (flags & 1)
  {
    FUN_0017b3b0(self);
  }
}
