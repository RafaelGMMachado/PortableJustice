#include "../include/function_names.h"
extern char D_006EBD70[];
extern char D_003E2DC0[];
extern char D_003FC0C8;
void Effect_type(void);
void __si_type_info_construct(void *, char *, void *);

void *EffectParticleEmitter_type(void)
{
    if (*(int *)D_006EBD70 == 0) {
        Effect_type();
        __si_type_info_construct(D_006EBD70, D_003E2DC0, &D_003FC0C8);
    }
    return D_006EBD70;
}
