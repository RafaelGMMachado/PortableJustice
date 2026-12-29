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
extern char D_003F6D38[];
extern char D_003F6D40[];
extern char D_00575A21[];
extern volatile int lib_sprintf(void *, void *, ...);
int script_cutScene(void *state, struct Args *args)
{
  char buf[0x110];
  char a[0x50];
  char b[0x50];
  FUN_0019d198(buf, state, args->a1);
  lib_sprintf(a, D_003F6D38, D_00575A21);
  lib_sprintf(b, D_003F6D40, FUN_0019d248(buf));
  return 0;
}
