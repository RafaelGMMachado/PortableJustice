/* Inicializador estatico do g++ (gerar_estatico.py): __static_initialization_and_destruction_0. */
#include "../include/function_names.h"
asm(".extern D_003FBB88, 4");
asm(".extern D_003FBB98, 4");
asm(".extern D_003FBB8C, 4");
asm(".extern D_003FBB90, 4");


extern int D_003FBB88;
extern float D_003FBB8C;
extern float D_003FBB90;
extern int *D_003FBB98;

extern int FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern void list_free_all(int **);
extern void handle_set(int **, int);

void FUN_002cc878(int init, int priority)
{
    if (priority == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FBB88);
            D_003FBB8C = 48.0f;
            D_003FBB90 = 84.0f;
            D_003FBB98 = 0;
            handle_set(&D_003FBB98, 0);
        } else {
            list_free_all(&D_003FBB98);
            FUN_0017c738(&D_003FBB88, 2);
        }
    }
}
