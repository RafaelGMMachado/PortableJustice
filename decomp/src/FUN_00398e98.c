#include "../include/function_names.h"
extern char D_006EC4D0[];
extern char D_003E5E40[];
extern char D_003E5D98[];
void SpawnEffectInterface_type(void);
void *Breakable_type(void);
void __class_type_info_construct(void *, char *, char *, int);

void *APCSpawnerCar_type(void)
{
    if (*(int *)D_006EC4D0 == 0) {
        SpawnEffectInterface_type();
        Breakable_type();
        __class_type_info_construct(D_006EC4D0, D_003E5E40, D_003E5D98, 2);
    }
    return D_006EC4D0;
}
