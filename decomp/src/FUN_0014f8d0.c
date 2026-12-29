#include "../include/function_names.h"
#include "../include/common.h"

/* Abre o menu principal: zera o estado, escolhe a cena de fundo e cria a tarefa do frontend. */
typedef struct Name9 { char c[9]; } Name9;
typedef struct Name6 { char c[6]; } Name6;

extern void task_add(void (*)(void), s32, char *, s32);
extern void task_frontendRunTask(void);

asm(".extern D_003F7408, 4");
asm(".extern D_003F8534, 1");
extern s32 D_003F7408, D_003F6ED4;
extern s32 D_003FAB24, D_003FAB28, D_003FAB2C, D_003FAB30, D_003FAB34, D_003FAB38, D_003FAB3C, D_003FAB40;
extern s32 D_003FAB44, D_003FAB48, D_003FAB4C, D_003FAB50, D_003FAB54, D_003FAB58, D_003FAB5C;
extern s8 D_003F8534;
extern Name9 D_003CBCA8[], D_003CBCB8[], D_00572870[];
extern Name6 D_003F7438[], D_00575A18[];
extern char D_003CBCC8[];

void FUN_0014f8d0(s32 a, s32 b) {
    D_003FAB28 = b;
    D_003FAB24 = 1;
    D_003FAB2C = 1;
    D_003FAB44 = 0;
    if (D_003F7408 != 0) {
        D_003FAB44 = 1;
        D_003F7408 = 0;
    }
    D_003F6ED4 = 1;
    D_003FAB3C = a ^ 1;
    D_003FAB54 = 0;
    D_003FAB58 = 0;
    D_003FAB30 = 0;
    D_003FAB34 = 0;
    D_003FAB38 = 0;
    D_003FAB40 = 0;
    D_003FAB5C = 0;
    D_003FAB48 = a;
    D_003F8534 = 0;
    if (a != 0) {
        D_00572870[0] = D_003CBCA8[0];
    } else {
        D_00572870[0] = D_003CBCB8[0];
    }
    D_00575A18[0] = D_003F7438[0];
    if (D_003FAB28 != 0) {
        D_003FAB4C = 0;
        D_003FAB50 = 3;
    }
    task_add(task_frontendRunTask, 900, D_003CBCC8, 1);
}
