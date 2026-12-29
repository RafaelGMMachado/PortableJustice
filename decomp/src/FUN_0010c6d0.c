/* Recentraliza a câmera atrás do jogador: com o botão 0x200 apertado e o analógico parado, mira 0x4000
   menos o ângulo do ator do controle (ou do outro jogador, ou -0x2000 se não houver nenhum) e guarda o
   giro até lá. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Pad {
    char pad0[0x10];
    s32 pressed; /* 0x10 */
    char pad14[4];
    f32 x;       /* 0x18 */
    f32 y;       /* 0x1C */
    char pad20[0x18];
} Pad;

typedef struct Actor {
    char pad0[4];
    u16 yaw; /* 0x04 */
} Actor;

typedef struct Player {
    char pad0[0x6C];
    Actor *actor; /* 0x6C */
    char pad70[0x48];
} Player;

typedef struct Camera {
    char pad0[0x38];
    s32 turn;     /* 0x38 */
    char pad3C[4];
    s32 pad_id;   /* 0x40 */
    char pad44[0x34];
    s16 target;   /* 0x78 */
    char pad7A[0x76];
    s8 locked;    /* 0xF0 */
    s8 other;     /* 0xF1 */
} Camera;

extern s32 D_003FAA60;
extern Player D_006C2D60[];
extern Pad *pad_input(s32 i);
extern s32 FUN_0010a5e8(Camera *c);
extern s32 FUN_00144098(s32 from, s16 to, s32 *out);

void FUN_0010c6d0(Camera *c)
{
    if (D_003FAA60 & 0x02000000)
        return;
    if (c->locked != 0)
        return;
    if (c->turn != 0)
        return;
    if (!(pad_input(c->pad_id)->pressed & 0x200))
        return;
    if (pad_input(c->pad_id)->x * pad_input(c->pad_id)->x
            + pad_input(c->pad_id)->y * pad_input(c->pad_id)->y < 0.032f) {
        Actor *a = D_006C2D60[c->pad_id].actor;
        if (a != 0) {
            c->target = 0x4000 - a->yaw;
        } else {
            s32 n = c->other;
            Actor *b;
            if (n >= 0 && (b = D_006C2D60[n].actor) != 0)
                c->target = 0x4000 - b->yaw;
            else
                c->target = -0x2000;
        }
        c->turn = FUN_00144098(FUN_0010a5e8(c), c->target, 0);
    }
}
