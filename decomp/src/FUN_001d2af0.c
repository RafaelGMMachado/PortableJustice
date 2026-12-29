/* PlayerStateCasting: procura, entre as 5 ações, a que tem o botão apertado e a inicia.
 * Nomes são hipóteses. */
#include "../include/common.h"

typedef struct Pad {
    char pad00[0x0C];
    u32 f0C;
    u32 f10;
    u32 f14;
} Pad;

typedef struct Actor {
    char pad000[0x368];
    s32 player;      /* 0x368 */
} Actor;

typedef struct Casting {
    Actor *owner;    /* 0x0 */
    char pad04[0xC];
    s32 button;      /* 0x10 */
    s32 active;      /* 0x14 */
} Casting;

extern u32 FUN_001cd158(s32 player, s32 button);
extern s32 FUN_001d2728(Casting *self, Pad *p);
extern void FUN_001d2bd8(Casting *self);
extern void FUN_001c9768(Actor *a, s32 button);

static inline s32 pad_has(Pad *p, u32 mask)
{
    if ((p->f10 & mask) || (p->f0C & mask) || (p->f14 & mask))
        return 1;
    return 0;
}

s32 FUN_001d2af0(Casting *self, Pad *p)
{
    s32 i;

    if (self->active) {
        FUN_001d2bd8(self);
        return 0;
    }
    for (i = 0; i < 5; i++) {
        if (pad_has(p, FUN_001cd158(self->owner->player, i))) {
            if (!FUN_001d2728(self, p)) return 0;
            FUN_001c9768(self->owner, i);
            self->button = i;
            return 1;
        }
   }
    return 0;
}
