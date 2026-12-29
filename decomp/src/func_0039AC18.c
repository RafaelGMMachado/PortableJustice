/* boss::PortalBall: typeinfo da classe (g++ 2.95), montado na primeira chamada: tipo pronto? senão monta o da
 * base e registra nome + base com FUN_00345c10 (__rtti_si). */
#include "../include/function_names.h"
extern char D_006EC6C0[];
extern char D_003E7F48[];
extern char D_006EC348[];
extern void SimpleAnimatedObject_type(void);
extern int __si_type_info_construct(void *, char *, void *);

void *boss_PortalBall_type(void)
{
    char *ti = D_006EC6C0;
    char *name;

    if (*(int *)D_006EC6C0 == 0) {
        SimpleAnimatedObject_type();
        name = D_003E7F48;
        __si_type_info_construct(ti, name, D_006EC348);
    }
    return ti;
}
