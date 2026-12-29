/* FUN_00244cc8 (SpellRapidFire): solta o alvo do ator e, no quadro final, encerra a habilidade. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct VE { s16 d; s16 i; void (*f)(void *); } VE;

typedef struct Actor {
    char p000[0x37C];
    s32 f37C;               /* 0x37C */
    char p380[0x4A8];
    s32 f828;               /* 0x828 */
} Actor;

typedef struct Spell {
    char p00[0x10];
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 tEnd;               /* 0x34 */
} Spell;

extern struct { s32 v; } D_003F736C;

void FUN_00244cc8(Spell *self)
{
    self->o->f828 = 0;
    self->o->f37C = 0;
    if (D_003F736C.v == self->tEnd) {
        self->f18 = 0;
        self->vt[2].f((char *)self + self->vt[2].d);
    }
}
