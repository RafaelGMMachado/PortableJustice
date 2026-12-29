/* Destrutor do g++ 2.95 (hipótese): solta o recurso de +0x194, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
#include "../include/function_names.h"
extern char D_003C4798[];
extern void SimpleAnimatedObject_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_001a4038(int);

struct Self {
    char *vtbl; /* 0x0 */
    char p4[400];
    int res; /* 0x194 */
};

void boss_PortalBall_destroy(struct Self *self, int flags)
{
    self->vtbl = D_003C4798;
    if (self->res != -1)
        FUN_001a4038(self->res);
    SimpleAnimatedObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
