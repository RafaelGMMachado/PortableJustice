/* FUN_001ae4a8: indice do nome na tabela de 22 entradas, ou 3. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Name { char *text; s32 a, b, c; } Name;

extern Name D_003A6460[];
extern s32 lib_strcmp(char *, char *);

s32 FUN_001ae4a8(char *name) {
    s32 i;

    for (i = 0; i < 22; i++) {
        if (!lib_strcmp(name, D_003A6460[i].text)) return i;
    }
    return 3;
}
