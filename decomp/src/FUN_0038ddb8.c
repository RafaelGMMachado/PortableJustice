#include "../include/function_names.h"
extern char D_006EB300[];
extern char D_003D8930[];
extern char D_003FC1E0;
void PlayerBot_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardPlayerBot_type(void)
{
    if (*(int *)D_006EB300 == 0) {
        PlayerBot_type();
        __si_type_info_construct(D_006EB300, D_003D8930, &D_003FC1E0);
    }
    return D_006EB300;
}
