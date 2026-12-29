/* Roda a lista de tarefas, na ordem de prioridade: pula as que têm algum bit de `skip` e, se
   `need` não for -1, as que não têm nenhum bit de `need`. O índice é global porque registrar ou
   tirar uma tarefa no meio do laço o corrige. Nomes são hipóteses. */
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

void task_run_all(s32 skip, s32 need)
{
    for (D_003F733C = 0; D_003F733C < D_003F7338; D_003F733C++) {
        if ((D_00561580[D_003F733C].flags & skip) == 0
            && (need == -1 || (D_00561580[D_003F733C].flags & need) != 0)) {
            D_00561580[D_003F733C].run();
        }
    }
}
