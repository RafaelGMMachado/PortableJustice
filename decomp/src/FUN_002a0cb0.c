#include "../include/function_names.h"
#include "../include/common.h"

extern void *handle_target(void *);
extern void *D_006CA758[];
asm(".extern D_003F98E0, 4");
extern s32 D_003F98E0;

s32 FUN_002a0cb0(s32 i)
{
    void **h;
    void *q;

    if (i >= 0 && i < D_003F98E0) {
        h = &D_006CA758[i];
        if (!*h)
            q = 0;
        else
            q = handle_target(h);
        if (q)
            return 1;
    }
    return 0;
}
