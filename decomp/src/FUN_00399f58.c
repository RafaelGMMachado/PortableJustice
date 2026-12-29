#include "../include/function_names.h"
extern char D_006EC560[];
extern char D_003E6470[];
extern char D_003FC210;
void ISlave_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardSlave_type(void)
{
    if (*(int *)D_006EC560 == 0) {
        ISlave_type();
        __si_type_info_construct(D_006EC560, D_003E6470, &D_003FC210);
    }
    return D_006EC560;
}
