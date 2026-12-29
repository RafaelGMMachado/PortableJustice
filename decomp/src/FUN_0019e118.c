/* Lê um float devolvido pelo script (classe do script, AMX). Nomes são hipóteses. */
#include "../include/function_names.h"
typedef int s32;
typedef float f32;

struct FUN_0019e118_Self {
    s32 unk0;
    void *amx;   /* 0x04 */
};

extern s32 amx_NameLength(void *amx, s32 *number);
extern s32 FUN_00323920(void *amx, const char *name, s32 *addr, s32 *value);
extern void debug_print(s32 type, const char *message, ...);
extern const char D_003D2DB8[];

s32 ScriptFileHelper_v10(struct FUN_0019e118_Self *self, const char *name, s32 *addr, s32 size, f32 *out)
{
    s32 number;
    s32 value;
    s32 err;

    amx_NameLength(self->amx, &number);
    if (size < number) {
        debug_print(4, D_003D2DB8, size, number);
        return 0;
    }
    err = FUN_00323920(self->amx, name, addr, &value);
    if (value != 0)
        *out = *(f32 *)&value;
    return err == 0;
}
