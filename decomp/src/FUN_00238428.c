/* FUN_00238428 (SpellRainingArrows): encerra a acao do ator se ela ainda for desta habilidade, desenha a mira
   e desativa a habilidade depois de 0x87 quadros. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct VE { s16 d; s16 i; void (*f)(void *); } VE;

typedef struct Actor { char p000[0x6F8]; char action[4]; } Actor;

typedef struct Spell {
    char p000[0x10];
    Actor *o;               /* 0x010 */
    char p014[0x18];
    VE *vt;                 /* 0x02C */
    char p030[0xC];
    s32 flags;              /* 0x03C */
    char p040[0x160];
    s32 tStart;             /* 0x1A0 */
} Spell;

extern s32 D_003F736C;
extern Spell *FUN_001d2720(void *);
extern void FUN_002388d0(Spell *);

void FUN_00238428(Spell *self)
{
    if (FUN_001d2720(self->o->action) == self)
        self->vt[6].f((char *)self + self->vt[6].d);
    FUN_002388d0(self);
    if (D_003F736C - self->tStart >= 0x87) {
        self->flags &= ~4;
        self->vt[2].f((char *)self + self->vt[2].d);
    }
}
