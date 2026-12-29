#include "../include/function_names.h"
extern char D_006EC570[];
extern char D_003E6480[];
extern char D_003FC148;
void IMaster_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardMaster_type(void)
{
    if (*(int *)D_006EC570 == 0) {
        IMaster_type();
        __si_type_info_construct(D_006EC570, D_003E6480, &D_003FC148);
    }
    return D_006EC570;
}
