/* FUN_0016fb30 (HUDTipMessage): depois de 30 quadros, o botao do jogador dono da dica (ou de qualquer um) a fecha. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj {
    char p0[0x534];
    s32 who;            /* 0x534 */
    char p538[0x108];
    s32 state;          /* 0x640 */
    char p644[0x17C];
    s32 button;         /* 0x7C0 */
    s32 frames;         /* 0x7C4 */
} Obj;

extern s32 D_003F85F8;
extern void HUDMessage_v10(Obj *o);
extern s32 FUN_0016b5c0(s32 a, s32 b, s32 c);
extern void FUN_0016ba78(Obj *o, f32 v);
extern void FUN_0016bcd8(Obj *o, s32 v);

void HUDTipMessage_v10(Obj *self)
{
    s32 hit;
    s32 i;

    HUDMessage_v10(self);
    if (self->state == 1)
        return;
    if (self->frames < 30)
        return;
    hit = 0;
    switch (self->who) {
    case 0:
        hit = FUN_0016b5c0(0, self->button, 0);
        break;
    case 1:
        hit = FUN_0016b5c0(1, self->button, 0);
        break;
    default:
        for (i = 0; i < D_003F85F8; i++) {
            hit = FUN_0016b5c0(i, self->button, 0);
            if (hit)
                break;
        }
        break;
    }
    if (hit) {
        FUN_0016ba78(self, 0.8f);
        FUN_0016bcd8(self, 1);
    }
}
