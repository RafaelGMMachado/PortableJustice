#include "../include/function_names.h"
#include "../include/common.h"

/* Por quadro: fim de jogo quando todos morreram e contagem para trocar de herói caído. */
typedef struct Hero {
    char pad0[12];
    f32 life;
    char pad10[168];
} Hero;

extern s32 game_is_paused(void);
extern s32 FUN_00149228(void);
extern void debug_print(s32, const char *, ...);
extern void FUN_00164e10(s32);
extern void death_task_start(s32);

asm(".extern D_003F75AC, 4");
asm(".extern D_003F75F4, 2");
extern s32 D_003FAC34, D_003FABCC, D_003F85F8, D_003F786C, D_003F75AC, D_003F7874;
extern s16 D_003F75F4;
extern s16 D_003FAC30[2];
extern Hero D_006C2D60[];
extern char D_003CE3A0[];

void players_check_dead(void) {
    s32 i, n;

    if (D_003FAC34 != 0 && D_003FABCC == 0 && D_003F85F8 != 0 && game_is_paused() == 0) {
        if (D_003F75AC == 0 || FUN_00149228() != 0) {
            D_003F7874 = 60;
            if (D_003F75F4 > 0) {
                D_003F75F4--;
                if (D_003F75F4 == 0) {
                    debug_print(2, D_003CE3A0);
                    FUN_00164e10(0);
                    death_task_start(0);
                }
            }
        }
    }
    if (D_003F786C == 0 && D_003F85F8 != 0 && D_003F85F8 != D_003FABCC) {
        for (i = 0; i < D_003F85F8; i++) {
            if (D_006C2D60[i].life <= 0.0f && D_003FAC30[i] > 0) {
                D_003FAC30[i]--;
            }
        }
    }
}
