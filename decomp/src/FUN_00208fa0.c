/* Destrutor do g++ 2.95 (hipótese): marca +0x24 se o dono tem +0x3DC, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
#include "../include/function_names.h"
extern char D_003B9550[];
extern void Spell_destroy(void *, int);
extern void FUN_0017b3b0(void *);

struct Dono {
    char p0[0x3DC];
    int x3DC;
};

struct Self {
    char p0[16];
    struct Dono *dono; /* 0x10 */
    char p14[16];
    int x24; /* 0x24 */
    char p28[4];
    char *vtbl; /* 0x2C */
};

void SpellFlashBang_destroy(struct Self *self, int flags)
{
    self->vtbl = D_003B9550;
    if (self->dono->x3DC != 0)
        self->x24 = 10;
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
