/* Lazy singleton: allocate and construct on first use. */
#include "../include/function_names.h"
asm(".extern D_003F9854, 4");
extern void *D_003F9854;
extern void *FUN_0017b380(int);
extern void *dirty_ParticleEffectQueue_construct(void *);

void *FUN_00296300(void)
{
    if (!D_003F9854)
        D_003F9854 = dirty_ParticleEffectQueue_construct(FUN_0017b380(0x318));
    return D_003F9854;
}
