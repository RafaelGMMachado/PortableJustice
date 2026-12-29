/* Roda `steps` passos de lógica: em cada um, as tarefas que não são de desenho, o contador de
   quadros e a limpeza dos botões recém-apertados e soltos, para só o primeiro passo os ver.
   No fim devolve esses botões, que as tarefas de desenho ainda leem. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef int s32;
typedef unsigned int u32;
typedef signed char s8;

typedef struct Pad {
    char pad0[0xC];
    s32 held;     /* 0x0C */
    s32 pressed;  /* 0x10 */
    s32 released; /* 0x14 */
    char pad18[0x20];
} Pad; /* 0x38 */

asm(".extern D_003F6ECC, 4");
asm(".extern D_003F7878, 4");

extern s8 D_003F7D52;
extern s32 D_003F6ECC;
extern s32 D_003F736C;
extern s32 D_003F7874;
extern s32 D_003F7878;
extern Pad D_005CE798[];

extern Pad *pad_input(s32 i);
extern void FUN_001481c8(s32 step);
extern void task_run_all(s32 skip, s32 need);
extern s32 game_is_paused(void);
extern void players_refresh_lists(void);
extern void players_check_dead(void);
extern void pad_vibration_update(void);

void core_run_steps(s32 steps)
{
    s32 pressed[2];
    s32 raw_pressed[2];
    s32 released[2];
    s32 raw_released[2];
    s32 i;
    s32 j;
    s32 step;
    s32 k;

    if (D_003F7D52 != 0) {
        D_003F7874 = 0;
    }
    for (i = 0; i < 2; i++) {
        pressed[i] = pad_input(i)->pressed;
        released[i] = pad_input(i)->released;
        raw_pressed[i] = D_005CE798[i].pressed;
        raw_released[i] = D_005CE798[i].released;
    }
    for (step = 0; step < steps; step++) {
        FUN_001481c8(step);
        task_run_all(1, -1);
        if (D_003F7D52 == 0 && game_is_paused() == 0 && D_003F6ECC == 0) {
            D_003F736C++;
        }
        for (j = 0; j < 2; j++) {
            pad_input(j)->pressed = 0;
            pad_input(j)->released = 0;
            D_005CE798[j].pressed = 0;
            D_005CE798[j].released = 0;
        }
        players_refresh_lists();
        players_check_dead();
        pad_vibration_update();
    }
    if (D_003F7874 > 0 && D_003F7878 == 0) {
        if ((pad_input(0)->held & 0xFF0FFFFF) == 0 && (pad_input(1)->held & 0xFF0FFFFF) == 0) {
            D_003F7874 = 0;
        } else {
            D_003F7874--;
        }
    }
    for (k = 0; k < 2; k++) {
        pad_input(k)->pressed = pressed[k];
        pad_input(k)->released = released[k];
        D_005CE798[k].pressed = raw_pressed[k];
        D_005CE798[k].released = raw_released[k];
    }
}
