/* Destrutor do g++ 2.95 (hipótese): desconta do contador global e destrói o sprite de +0x118, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
#include "../include/function_names.h"
extern char D_003C4330[];
extern void Breakable_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void SimpleBehavior_destroy(void *, int);

struct Cont {
    char p0[0x4A0];
    int n;
};
extern struct { struct Cont *p; } D_003F9AB0;

struct Self {
    char *vtbl; /* 0x0 */
    char p4[276];
    char spr[4]; /* 0x118 */
};

void boss_Generator_destroy(struct Self *self, int flags)
{
    self->vtbl = D_003C4330;
    if (D_003F9AB0.p != 0)
        D_003F9AB0.p->n--;
    SimpleBehavior_destroy(self->spr, 2);
    Breakable_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
