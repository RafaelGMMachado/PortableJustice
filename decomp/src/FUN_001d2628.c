/* FUN_001d2628: falso só quando o controle do jogador tem o botão modificador e o botão da ação
 * (hipótese sobre o significado das máscaras). Sem botão configurado (< 0) também devolve falso. */
#include "../include/function_names.h"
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

typedef struct Action {
    Actor *owner;    /* 0x0 */
    char pad04[0xC];
    s32 button;      /* 0x10 */
} Action;

extern u32 D_003FAD20[2];

extern Pad *player_pad_input(s32 player);
extern u32 FUN_001cd158(s32 player, s32 button);

static inline s32 pad_has(Pad *p, u32 mask)
{
    if ((p->f10 & mask) || (p->f0C & mask) || (p->f14 & mask))
        return 1;
    return 0;
}

s32 FUN_001d2628(Action *self)
{
    if (self->button >= 0) {
        Pad *p = player_pad_input(self->owner->player);
        Actor *a = self->owner;

        if (!pad_has(p, D_003FAD20[a->player]) || !pad_has(p, FUN_001cd158(a->player, self->button)))
            return 1;
        return 0;
    }
    return 0;
}
