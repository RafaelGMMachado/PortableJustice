/* Se algum heroi ainda esta vivo e nada bloqueia, abre a tela pedida pelo jogador. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Actor Actor;
typedef struct Def {
    char pad0[0xC];
    f32 health;         /* 0x0C */
    char pad10[0x5C];
    Actor *actor;       /* 0x6C */
    char pad70[0x48];
} Def;

extern s32 D_003F85F8;
extern Def D_006C2D60[];
extern s32 D_003FAE58;
extern s32 D_003FAE40;
extern s32 D_003FAE50;
extern s8 D_003F7D52;
extern s8 D_003FAEA1;
extern s32 D_003FAE6C;
extern s32 D_003FAE60;
extern s8 D_003FAE2A;

extern s64 actor_get_flags(Actor *a);
extern s32 player_is_present(s32 player);
extern void FUN_00179e10(void);
extern void FUN_00169bc0(s8 player, s32 a, s32 b);
extern void FUN_00179e90(s32 a, s32 b);

void FUN_00179a10(s32 player) {
    s32 i;
    s32 alive = 0;

    for (i = 0; i < D_003F85F8; i++) {
        if (D_006C2D60[i].actor != 0 && !(actor_get_flags(D_006C2D60[i].actor) & 0x800000)) {
            if (D_006C2D60[i].health > 0.0f) {
                alive = 1;
            }
        }
    }
    if (alive && D_003FAE58 == 0 && D_003FAE40 == -1 && D_003FAE50 == 0 &&
        (D_003F7D52 == 0 || player_is_present(player) != 0)) {
        FUN_00179e10();
        D_003FAEA1 = player;
        D_003FAE6C = 0;
        D_003FAE60 = 0;
        D_003FAE2A = 0;
        FUN_00169bc0(player, 1, 0);
        FUN_00179e90(3, 0);
    }
}
