#include "../include/function_names.h"
extern char D_006EBF38[];
extern char D_003E3EC8[];
extern char D_003FC228;
void IBehaviorThread_type(void);
void __si_type_info_construct(void *, char *, void *);

void *DummyBehaviorThread_type(void)
{
    if (*(int *)D_006EBF38 == 0) {
        IBehaviorThread_type();
        __si_type_info_construct(D_006EBF38, D_003E3EC8, &D_003FC228);
    }
    return D_006EBF38;
}
