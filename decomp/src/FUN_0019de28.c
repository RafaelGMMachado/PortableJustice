/* Como a FUN_0019df60, mas sem saida: le o parametro AMX se couber em `max`. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef int s32;

typedef struct { s32 pad00; void *amx; } FUN_0019de28_Self;

extern void amx_NameLength(void *amx, s32 *len);
extern s32 FUN_003234e8(void *amx, void *a, void *b);
extern void debug_print(s32 type, const char *message, ...);
extern const char D_003D2CD0[];

s32 ScriptFileHelper_v3(FUN_0019de28_Self *self, void *a, void *b, s32 max)
{
    s32 len;

    amx_NameLength(self->amx, &len);
    if (max < len) {
        debug_print(4, D_003D2CD0, len);
        return 0;
    }
    return FUN_003234e8(self->amx, a, b) == 0;
}
