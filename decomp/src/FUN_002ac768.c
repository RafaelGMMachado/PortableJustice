/* Destrutor do g++ 2.95 (hipótese): solta o recurso de +0x118 e o sprite de +0x11C, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
#include "../include/function_names.h"
extern char D_003C1C08[];
extern void Breakable_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_001a4038(int);
extern void SimpleBehavior_destroy(void *, int);

struct Self {
    char *vtbl; /* 0x0 */
    char p4[276];
    int res; /* 0x118 */
    char spr[4]; /* 0x11C */
};

void HydrogenGenerator_destroy(struct Self *self, int flags)
{
    self->vtbl = D_003C1C08;
    if (self->res != -1)
        FUN_001a4038(self->res);
    SimpleBehavior_destroy(self->spr, 2);
    Breakable_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
