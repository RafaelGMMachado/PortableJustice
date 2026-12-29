/* FUN_001d5748 (PlayerStateHitReact): no fim da reacao, volta ao estado anterior (3, 4 e 5 voltam ao 0). Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef short s16; typedef int s32; typedef float f32;

struct VE { s16 d; s16 pad; s32 (*fn)(void *, s32); };
typedef struct Item { char p0[0xC]; struct VE *vt; } Item;
typedef struct Inner {
    char p0[0x72C];
    Item *items[22];
    s32 cur;            /* 0x784 */
    s32 prev;           /* 0x788 */
    s32 next;           /* 0x78C */
} Inner;
typedef struct Obj { Inner *p; s32 x4; s32 x8; } Obj;

extern s32 D_003F736C;
extern void FUN_001c8be8(Inner *, f32);

static inline void set_state(Inner *p, s32 st)
{
    Item *it = p->items[p->cur];
    struct VE *e = &it->vt[5];

    if (e->fn((char *)it + e->d, st))
        p->next = st;
}

void PlayerStateHitReact_v3(Obj *self)
{
    FUN_001c8be8(self->p, 1.0f);
    if (D_003F736C >= self->x8 - 1) {
        Inner *p = self->p;
        s32 prev = p->prev;

        if (prev == 4)
            set_state(p, 0);
        else if (prev == 3)
            set_state(p, 0);
        else if (prev == 5)
            set_state(p, 0);
        else {
            s32 st = prev;
            prev = 0; /* sem efeito; separa os registradores de prev e st (move s1,a1) */
            set_state(p, st);
        }
    }
}
