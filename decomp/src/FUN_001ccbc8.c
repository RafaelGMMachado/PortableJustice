/* FUN_001ccbc8: zera os contadores, avisa o efeito procurado na lista do jogador e limpa a entrada dele. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef short s16; typedef int s32; typedef unsigned char u8;

struct VE { s16 d; s16 pad; void *(*fn)(); };
typedef struct Item { char p0[8]; struct VE *vt; } Item;
typedef struct Obj {
    struct VE *vt;
    char p4[0x364];
    s32 player;         /* 0x368 */
    char p36C[0x58];
    s16 x3C4;
    s16 x3C6;
} Obj;
typedef struct Player {
    char p0[0x18];
    s32 x18;
    char p1C[0x30];
    s32 x4C;
    char p50[0x68];
} Player;

extern void *EffectPlayerRegenerate_type(void);
extern Player D_006C2D60[];

void FUN_001ccbc8(Obj *self)
{
    char *list;
    struct VE *e;
    Item *it;

    self->x3C4 = 0;
    self->x3C6 = 0;
    list = self->vt[42].fn((char *)self + self->vt[42].d);
    e = *(struct VE **)list + 4;
    list += e->d;
    it = e->fn(list, EffectPlayerRegenerate_type());
    if (it) {
        struct VE *f = &it->vt[34];
        char *that = (char *)it + f->d;

        f->fn(that, it->vt[23].fn((char *)it + it->vt[23].d));
    }
    D_006C2D60[self->player].x4C = 0;
    D_006C2D60[self->player].x18 = 0;
}
