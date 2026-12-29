#include "../include/function_names.h"
extern char D_006EBE90[];
extern char D_003E3D90[];
extern char D_003FC188;
void IAnimation_type(void);
void __si_type_info_construct(void *, char *, void *);

void *CreatureAnimation_type(void)
{
    if (*(int *)D_006EBE90 == 0) {
        IAnimation_type();
        __si_type_info_construct(D_006EBE90, D_003E3D90, &D_003FC188);
    }
    return D_006EBE90;
}
