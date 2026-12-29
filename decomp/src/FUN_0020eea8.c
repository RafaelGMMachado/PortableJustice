/* Destrutor do g++ 2.95 (hipótese): solta o recurso de +0x68, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
#include "../include/function_names.h"
extern char D_003B97B0[];
extern void Spell_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_001a4038(int);

struct Self {
    char p0[44];
    char *vtbl; /* 0x2C */
    char p30[56];
    int res; /* 0x68 */
};

void SpellFlyingCharge_destroy(struct Self *self, int flags)
{
    self->vtbl = D_003B97B0;
    if (self->res != 0)
        FUN_001a4038(self->res);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
