#include "../include/function_names.h"
extern char D_006EA3D0[];
extern char D_003E3DC0[];
extern char D_003E3DD0[];
void ICreature_type(void);
void *GameObject_type(void);
void __class_type_info_construct(void *, char *, char *, int);

void *Creature_type(void)
{
    if (*(int *)D_006EA3D0 == 0) {
        ICreature_type();
        GameObject_type();
        __class_type_info_construct(D_006EA3D0, D_003E3DC0, D_003E3DD0, 2);
    }
    return D_006EA3D0;
}
