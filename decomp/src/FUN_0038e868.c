#include "../include/function_names.h"
extern char D_006EB460[];
extern char D_003D9D58[];
extern char D_003FC0C8;
void Effect_type(void);
void __si_type_info_construct(void *, char *, void *);

void *Power_EffectSwapPlayer_type(void)
{
    if (*(int *)D_006EB460 == 0) {
        Effect_type();
        __si_type_info_construct(D_006EB460, D_003D9D58, &D_003FC0C8);
    }
    return D_006EB460;
}
