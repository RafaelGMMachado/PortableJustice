#include "../include/function_names.h"
struct Args
{
  int a0;
  int a1;
  int a2;
  int a3;
  int a4;
};
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d240(void *);
extern int FUN_0019d248(void *);
extern char D_00575238[];
extern long long lib_strcpy(void *, int);
int script_setEntrance(void *state, struct Args *args)
{
  char buf[0x110];
  FUN_0019d198(buf, state, args->a1);
  lib_strcpy(D_00575238, FUN_0019d248(buf));
  return 0;
}
