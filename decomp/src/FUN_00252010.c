/* Destrutor do g++ 2.95 (hipótese): solta os recursos de +0x40 e +0x44, chama o destrutor da base e, com o
 * bit 0 de flags, libera o objeto. */
#include "../include/function_names.h"
extern char D_003BBC28[];
extern void Spell_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_001a4038(int);

struct Self {
    char p0[44];
    char *vtbl; /* 0x2C */
    char p30[16];
    int res[2]; /* 0x40, 0x44 */
};

void SpellSGSuperPunch_destroy(struct Self *self, int flags)
{
    self->vtbl = D_003BBC28;
    FUN_001a4038(self->res[0]);
    if (self->res[0] == -1)
        FUN_001a4038(self->res[1]);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
