/* Comando de script: avança um valor em passos até o limite; devolve 1 quando chega. */
#include "../include/function_names.h"
#include "../include/common.h"

extern s32 D_003FABCC;
extern f32 D_003FAB9C;

s32 script_decayPlayerLights(void *ctx, s32 *args)
{
    f32 limit;
    f32 v;
    f32 step;

    if (D_003FABCC == 2)
        limit = (f32)args[2] / 100.0f;
    else
        limit = (f32)args[1] / 100.0f;

    step = args[3] / 100.0f;
    D_003FAB9C += step;
    if ((step > 0.0f && D_003FAB9C >= limit) || (step < 0.0f && D_003FAB9C <= limit)) {
        D_003FAB9C = limit;
        return 1;
    }
    return 0;
}
