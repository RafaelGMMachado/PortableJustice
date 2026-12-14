#include "../include/common.h"
extern char D_003B3308[];
extern void FUN_0011b358(char *);
extern s64 FUN_00188fc8(char *);
extern s32 FUN_00188fd0(char *, volatile u64);
char *FUN_00135728(char *self, char *obj)
{
  char *new_var;
 do { if (1) { FUN_0011b358(self); *((char **) (self + 8)) = D_003B3308; new_var = self + 0xC; *((int *) new_var) = 0; } FUN_00188fd0(obj, FUN_00188fc8(obj) | 0x200); *((int *) (self + 0xC)) = 0; return self; } while (0);
}
