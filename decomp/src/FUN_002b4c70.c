/* Destrutor do g++ 2.95 (hipótese): destrói o objeto de +0x58, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
#include "../include/function_names.h"
extern char D_003C0328[];
extern void GameObject_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_001730e0(void *, int);

struct Self {
    char *vtbl; /* 0x0 */
    char p4[84];
    void *obj; /* 0x58 */
};

void LightObject_destroy(struct Self *self, int flags)
{
    self->vtbl = D_003C0328;
    if (self->obj != 0)
        FUN_001730e0(self->obj, 3);
    GameObject_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
