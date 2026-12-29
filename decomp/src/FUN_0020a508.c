/* Destrutor do g++ 2.95 (hipótese): marca +0x24 se o dono tem +0x3DC, destrói +0x54 e +0x44, chama o destrutor da base e, com o bit 0 de flags, libera o
 * objeto. Mesma família da FUN_00252010. */
#include "../include/function_names.h"
extern char D_003B95E8[];
extern void Spell_destroy(void *, int);
extern void FUN_0017b3b0(void *);
extern void FUN_00196ee8(void *, int);
extern void list_free_all(void *);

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
    char p30[20];
    char x44[0x10]; /* 0x44 */
    char x54[4]; /* 0x54 */
};

void SpellGrappleClaw_destroy(struct Self *self, int flags)
{
    self->vtbl = D_003B95E8;
    if (self->dono->x3DC != 0)
        self->x24 = 10;
    FUN_00196ee8(self->x54, 2);
    list_free_all(self->x44);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
