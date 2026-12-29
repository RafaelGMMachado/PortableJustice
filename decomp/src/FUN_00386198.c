/* Procura `name` na tabela D_003A54E8 ({valor, nome}, terminada por nome nulo). Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef int s32;

typedef struct { s32 value; const char *name; } FUN_00386198_Entry;

extern FUN_00386198_Entry D_003A54E8[];
extern s32 lib_strcasecmp(const char *a, const char *b);

s32 GadsManagerImpl_v31(void *self, const char *name, s32 *out)
{
    FUN_00386198_Entry *e;

    for (e = D_003A54E8; e->name != 0; e++) {
        if (lib_strcasecmp(name, e->name) == 0) {
            if (out != 0)
                *out = e->value;
            return 1;
        }
    }
    return 0;
}
