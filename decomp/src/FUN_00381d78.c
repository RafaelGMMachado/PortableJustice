#include "../include/function_names.h"
extern int D_003FC0C8;
asm(".extern D_003FC0C8, 4");
extern int D_006E9D38[];
extern char D_003CB0F8[];
int *Effect_type(void);
void __si_type_info_construct(void *, char *, void *);

int *EffectOnFire_type(void)
{
    if (!D_006E9D38[0]) {
        Effect_type();
        __si_type_info_construct(D_006E9D38, D_003CB0F8, &D_003FC0C8);
    }
    return D_006E9D38;
}
