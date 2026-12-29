#include "../include/function_names.h"
extern char D_006EBDB0[];
extern char D_003E2ED8[];
extern char D_003FC180;
void ISteering_type(void);
void __si_type_info_construct(void *, char *, void *);

void *CritterSteering_type(void)
{
    if (*(int *)D_006EBDB0 == 0) {
        ISteering_type();
        __si_type_info_construct(D_006EBDB0, D_003E2ED8, &D_003FC180);
    }
    return D_006EBDB0;
}
