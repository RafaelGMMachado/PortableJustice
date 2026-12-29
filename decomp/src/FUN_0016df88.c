/* HUDBriefMessage: diz se a troca com o outro jogador é possível agora. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

struct VT { char p[0x30]; s16 delta; s16 idx; s32 (*fn)(void *); };
typedef struct { char p[0x368]; void *x368; } Arg1;
typedef struct { char p[0x64C]; struct VT *vt; char q[0x758 - 0x650]; s32 x758; } Obj;
extern void *pad_input(s32);
extern void *player_pad_input(void *);
extern s32 FUN_001ccca8(s32);

static inline s32 player(Obj *o)
{
    return o->vt->fn((char *)o + o->vt->delta);
}

s32 HUDBriefMessage_v5(Obj *o, Arg1 *a)
{
    s32 n;
    s32 t;

    if (o->x758 >= 0) {
        n = 0;
        if (player(o) == 2) n = 1;
        if (pad_input(n) == player_pad_input(a->x368)) {
            if (player(o) == 1)
                return 1;
            if (player(o) == 2)
                return 1;
            if (n)
                n = 0;
            else
                n = 1;
            return FUN_001ccca8(n);
        }
        return 0;
    }
    return 0;
}
