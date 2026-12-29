#include "../include/function_names.h"
extern char D_006EBEF8[];
extern char D_003E3E78[];
extern char D_003FC188;
void IAnimation_type(void);
void __si_type_info_construct(void *, char *, void *);

void *DummyAnimation_type(void)
{
    if (*(int *)D_006EBEF8 == 0) {
        IAnimation_type();
        __si_type_info_construct(D_006EBEF8, D_003E3E78, &D_003FC188);
    }
    return D_006EBEF8;
}
