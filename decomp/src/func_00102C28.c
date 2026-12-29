#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Args { s32 count; s32 index; } Args;
extern s32 D_003F85F8;

/* Comando de script esvaziado: percorre os índices (ou confere o pedido) e não faz nada. */
s32 script_removePlayerItem(void *vm, Args *args) {
    s32 index = args->index;
    s32 i;

    if (index == -1) {
        for (i = 0; i < D_003F85F8; i++) {
        }
    } else if (index >= D_003F85F8) {
        return 0;
    }
    return 0;
}
