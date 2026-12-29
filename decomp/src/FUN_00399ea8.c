#include "../include/function_names.h"
extern char D_006EC540[];
extern char D_003E6440[];
extern char D_003FC180;
void ISteering_type(void);
void __si_type_info_construct(void *, char *, void *);

void *StandardSteering_type(void)
{
    if (*(int *)D_006EC540 == 0) {
        ISteering_type();
        __si_type_info_construct(D_006EC540, D_003E6440, &D_003FC180);
    }
    return D_006EC540;
}
