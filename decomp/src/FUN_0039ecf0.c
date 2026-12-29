#include "../include/function_names.h"
extern void ClothBase_destroy(void *, int);

void Cloth_PS2_v2(void *o, int flags)
{
    ClothBase_destroy(o, flags);
}
