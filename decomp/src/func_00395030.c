#include "../include/function_names.h"
extern char D_006EBEB8[];
extern char D_003E3E30[];
extern char D_003FC180;
void ISteering_type(void);
void __si_type_info_construct(void *, char *, void *);

void *DummySteering_type(void)
{
    if (*(int *)D_006EBEB8 == 0) {
        ISteering_type();
        __si_type_info_construct(D_006EBEB8, D_003E3E30, &D_003FC180);
    }
    return D_006EBEB8;
}
