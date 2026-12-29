/* Tira uma tarefa da lista e corrige o índice do laço que estiver rodando. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef int s32;

typedef struct Task {
    void (*run)(void);
    s32 prio;
    const char *name;
    s32 flags;
} Task;

asm(".extern D_003F7338, 4");
asm(".extern D_003F733C, 4");

extern s32 D_003F7338;
extern s32 D_003F733C;
extern Task D_00561580[];
extern void FUN_001484b0(void);

void task_remove(void (*run)(void))
{
    s32 i;

    for (i = 0; i < D_003F7338; i++) {
        if (D_00561580[i].run == run) {
            break;
        }
    }
    if (i != D_003F7338) {
        if (D_003F733C >= i) {
            D_003F733C--;
        }
        for (; i < D_003F7338 - 1; i++) {
            D_00561580[i] = *(D_00561580 + i + 1);
        }
        D_003F7338--;
        FUN_001484b0();
    }
}
