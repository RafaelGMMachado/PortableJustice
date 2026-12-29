/* Le a string do parametro AMX se couber em `max`; devolve 1 em caso de sucesso. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef int s32;

typedef struct { s32 pad00; void *amx; } FUN_0019df60_Self;

extern void amx_NameLength(void *amx, s32 *len);
extern s32 FUN_003236e0(void *amx, void *a, void *b, s32 *out);
extern void debug_print(s32 type, const char *message, ...);
extern const char D_003D2CD0[];

s32 ScriptFileHelper_v5(FUN_0019df60_Self *self, void *a, void *b, s32 max, s32 *out)
{
    s32 len;
    s32 dummy;

    amx_NameLength(self->amx, &len);
    if (max < len) {
        debug_print(4, D_003D2CD0, len);
        return 0;
    }
    return FUN_003236e0(self->amx, a, b, out ? out : &dummy) == 0;
}
