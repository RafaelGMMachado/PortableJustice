#include "../include/function_names.h"
extern char D_006EC580[];
extern char D_003E6498[];
extern char D_003FC188;
void IAnimation_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardAnimation_type(void)
{
    if (*(int *)D_006EC580 == 0) {
        IAnimation_type();
        __si_type_info_construct(D_006EC580, D_003E6498, &D_003FC188);
    }
    return D_006EC580;
}
