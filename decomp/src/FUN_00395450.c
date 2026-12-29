#include "../include/function_names.h"
extern char D_006EBF78[];
extern char D_003E3F18[];
extern char D_003FC150;
void ICreature_type(void);
void __si_type_info_construct(void *, char *, void *);

void *DummyCreature_type(void)
{
    if (*(int *)D_006EBF78 == 0) {
        ICreature_type();
        __si_type_info_construct(D_006EBF78, D_003E3F18, &D_003FC150);
    }
    return D_006EBF78;
}
