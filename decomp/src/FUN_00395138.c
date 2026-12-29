#include "../include/function_names.h"
extern char D_006EBEE8[];
extern char D_003E3E68[];
extern char D_003FC148;
void IMaster_type(void);
void __si_type_info_construct(void *, char *, void *);

void *DummyMaster_type(void)
{
    if (*(int *)D_006EBEE8 == 0) {
        IMaster_type();
        __si_type_info_construct(D_006EBEE8, D_003E3E68, &D_003FC148);
    }
    return D_006EBEE8;
}
