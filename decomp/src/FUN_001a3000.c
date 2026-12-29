/* Valor associado ao nome na tabela D_00697D38, do fim para o comeco; 0 se nao achar. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef int s32;

typedef struct { const char *name; s32 value; s32 pad08[3]; } FUN_001a3000_Entry;

extern FUN_001a3000_Entry D_00697D38[];
asm(".extern D_003F7FA4, 4");
extern s32 D_003F7FA4;
extern const char D_003D33D8[];
extern s32 lib_strcasecmp(const char *a, const char *b);
extern void debug_print(s32 type, const char *message, ...);

s32 FUN_001a3000(const char *name, s32 quiet)
{
    s32 i;

    for (i = D_003F7FA4 - 1; i >= 0; i--) {
        if (lib_strcasecmp(D_00697D38[i].name, name) == 0)
            return D_00697D38[i].value;
    }
    if (!quiet)
        debug_print(8, D_003D33D8, name);
    return 0;
}
