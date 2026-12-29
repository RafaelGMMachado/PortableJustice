/* MMPrison: typeinfo da classe (g++ 2.95), montado na primeira chamada: tipo pronto? senão monta o da
 * base e registra nome + base com FUN_00345c10 (__rtti_si). */
#include "../include/function_names.h"
extern char D_006EC660[];
extern char D_003E6AC0[];
extern char D_006EC640[];
extern void ScriptActor_type(void);
extern int __si_type_info_construct(void *, char *, void *);

void *MMPrison_type(void)
{
    char *ti = D_006EC660;
    char *name;

    if (*(int *)D_006EC660 == 0) {
        ScriptActor_type();
        name = D_003E6AC0;
        __si_type_info_construct(ti, name, D_006EC640);
    }
    return ti;
}
