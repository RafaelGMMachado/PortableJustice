#include "../include/function_names.h"
struct S { char p[8]; char *f8; };
extern struct S D_006C7630;
extern char D_003B57F0[];
extern void ScriptFunction_destroy(struct S *, int);

void FUN_00266930(void)
{
    D_006C7630.f8 = D_003B57F0;
    ScriptFunction_destroy(&D_006C7630, 2);
}
