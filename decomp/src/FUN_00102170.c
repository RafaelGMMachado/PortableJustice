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
extern char D_003F7F39;
extern char D_00575A18[];
extern int FUN_001020a8(void);
extern void FUN_00164e10(int);
extern void lib_strcpy(void *, int);
int script_simpleNewWorld(void *state, struct Args *args)
{
    char buf[0x110];
    unsigned int new_var4;
    char new_var2;

    new_var4 = 0;

    FUN_0019d198(buf, state, (*args).a1);

    new_var2 = D_003F7F39;

    if (new_var2 || (!FUN_001020a8())) {
        FUN_00164e10(new_var4);
        lib_strcpy(D_00575A18, FUN_0019d248(buf));
    }

    return 0;
}
