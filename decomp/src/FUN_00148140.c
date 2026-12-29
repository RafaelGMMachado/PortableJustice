/* Passos de lógica que o quadro deve: entre 1 e 2. Nomes são hipóteses. */
#include "../include/function_names.h"
typedef int s32;
typedef signed char s8;

asm(".extern D_003F7288, 4");
asm(".extern D_003F729C, 1");

extern s32 D_003F7288;
extern s8 D_003F729C;
extern s32 D_003FAA88;

static inline const s32 *imax(const s32 *a, const s32 *b)
{
    return *a < *b ? b : a;
}

static inline const s32 *imin(const s32 *a, const s32 *b)
{
    return *b < *a ? b : a;
}

s32 frame_steps_due(void)
{
    if (D_003F7288 == 0) {
        s32 one = 1;
        s32 two = 2;
        return *imin(&two, imax(&one, &D_003FAA88));
    } else {
        s32 one = 1;
        s32 steps = D_003F729C + 1;
        s32 two = 2;
        return *imin(&two, imax(&one, &steps));
    }
}
