#include "../include/function_names.h"
typedef int s32;

typedef struct Self {
    char pad00[0x34];
    s32 f34;                /* 0x34 */
    s32 f38;                /* 0x38 */
    s32 f3C;                /* 0x3C */
} Self;

extern void FUN_001f6968(Self *self);
extern s32 FUN_001f6628(Self *self);
extern s32 Power_GlowOscillator_v2(void *fade);

s32 Power_GLGlowOscillator_v2(Self *self)
{
    s32 busy;

    if (self->f38 != 0)
        FUN_001f6968(self);
    if (self->f34 != 0)
        FUN_001f6628(self);
    busy = (self->f38 != 0) | (self->f34 != 0);
    /* um só return: com um return por ramo o cc1 troca o `!= 0` por uma cópia */
    return self->f3C ? (busy | Power_GlowOscillator_v2(self)) != 0 : busy != 0;
}
