#include "../include/function_names.h"
asm(".extern D_003FC1F8, 8");
extern char D_006EB470[];
extern char D_003DA970[];
extern char D_003FC1F8[8];
extern void Power_GlowOscillator_type(void);
extern void __si_type_info_construct(void *, char *, void *);

void *Power_GLGlowOscillator_type(void)
{
    if (*(int *)D_006EB470 == 0) {
        Power_GlowOscillator_type();
        __si_type_info_construct(D_006EB470, D_003DA970, D_003FC1F8);
    }
    return D_006EB470;
}
