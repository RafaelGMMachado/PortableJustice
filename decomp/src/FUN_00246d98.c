/* FUN_00246d98 (SpellBCScream): no quadro marcado encerra a magia pela vtable; antes disso atualiza. */
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void (*f)(void *); } VE;

typedef struct Scream {
    char p00[0x2C];
    VE *vt;                 /* 0x2C */
    char p30[0x3C];
    s32 tEnd;               /* 0x6C */
} Scream;

extern s32 D_003F736C;
extern void FUN_00246de8(Scream *);

void FUN_00246d98(Scream *self)
{
    if (self->tEnd == D_003F736C)
        self->vt[2].f((char *)self + self->vt[2].d);
    else
        FUN_00246de8(self);
}
