/* boss::BigBrainiacBehavior: typeinfo da classe (g++ 2.95), montado na primeira chamada: tipo pronto? senão monta o da
 * base e registra nome + base com FUN_00345c10 (__rtti_si). */
#include "../include/function_names.h"
extern char D_006EC670[];
extern char D_003E6D88[];
extern char D_006EC5E0[];
extern void StandardBehavior_type(void);
extern int __si_type_info_construct(void *, char *, void *);

void *boss_BigBrainiacBehavior_type(void)
{
    char *ti = D_006EC670;
    char *name;

    if (*(int *)D_006EC670 == 0) {
        StandardBehavior_type();
        name = D_003E6D88;
        __si_type_info_construct(ti, name, D_006EC5E0);
    }
    return ti;
}
