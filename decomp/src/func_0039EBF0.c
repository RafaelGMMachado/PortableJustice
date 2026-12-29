/* boss::DoomsdayCloner: typeinfo da classe (g++ 2.95), montado na primeira chamada: tipo pronto? senão monta o da
 * base e registra nome + base com FUN_00345c10 (__rtti_si). */
#include "../include/function_names.h"
extern char D_006ECA70[];
extern char D_003EB858[];
extern char D_006EBE50[];
extern void Breakable_type(void);
extern int __si_type_info_construct(void *, char *, void *);

void *boss_DoomsdayCloner_type(void)
{
    char *ti = D_006ECA70;
    char *name;

    if (*(int *)D_006ECA70 == 0) {
        Breakable_type();
        name = D_003EB858;
        __si_type_info_construct(ti, name, D_006EBE50);
    }
    return ti;
}
