/* Destrutor do g++ 2.95 (hipótese): solta o recurso global quando o último objeto some, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
#include "../include/function_names.h"
extern char D_003BA8D0[];
extern void Barrier_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_001a4038(int);
extern void FUN_00196008(void *);
/* gp-extern-first: %gp_rel fora do delay slot exige o .extern antes do uso */
#ifdef __mips__
__asm__(".extern D_003F8DE0, 4");
__asm__(".extern D_003F8DE4, 4");
#endif
extern int D_003F8DE0;
extern int D_003F8DE4;

struct Self {
    char *vtbl; /* 0x0 */
};

void BarrierWall_destroy(struct Self *self, int flags)
{
    self->vtbl = D_003BA8D0;
    FUN_00196008(self);
    if (--D_003F8DE0 == 0) {
        FUN_001a4038(D_003F8DE4);
        D_003F8DE4 = -1;
    }
    Barrier_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
