/* PlayerBotStateKnockBack: typeinfo da classe (g++ 2.95), montado na primeira chamada: tipo pronto? senão monta o da
 * base e registra nome + base com FUN_00345c10 (__rtti_si). */
#include "../include/function_names.h"
extern char D_006EB350[];
extern char D_003D8C78[];
extern char D_006EB310[];
extern void PlayerBotState_type(void);
extern int __si_type_info_construct(void *, char *, void *);

void *PlayerBotStateKnockBack_type(void)
{
    char *ti = D_006EB350;
    char *name;

    if (*(int *)D_006EB350 == 0) {
        PlayerBotState_type();
        name = D_003D8C78;
        __si_type_info_construct(ti, name, D_006EB310);
    }
    return ti;
}
