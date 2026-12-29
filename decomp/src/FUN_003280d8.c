#include "../include/common.h"

struct O {
    float f0, f4, f8, fC, f10, f14, f18, f1C;
    int f20;
};
extern struct O D_003AA4B0;
#ifdef __mips__
extern s64 FUN_00327f90(struct O *o, s64 color);
extern s64 FUN_00328038(struct O *o);
#else
/* devolvem 32 bits, que o console estende com sinal */
extern s32 FUN_00327f90(struct O *o, u32 color);
extern s32 FUN_00328038(struct O *o);
#endif

s64 FUN_003280d8(struct O *o, s64 *color, int k)
{
    if (!o) {
        return 0x80808080u;
    }
    D_003AA4B0.f0 = o->f0;
    D_003AA4B0.f4 = o->f4;
    D_003AA4B0.f8 = o->f8;
    D_003AA4B0.fC = o->fC;
    D_003AA4B0.f10 = o->f10 * 0.5f + 0.5f;
    D_003AA4B0.f14 = o->f14 * 0.5f + 0.5f;
    D_003AA4B0.f18 = o->f18 * 0.5f + 0.5f;
    D_003AA4B0.f1C = o->f1C * 0.5f + 0.5f;
    o->f20 = k;
    if (!color) {
        return FUN_00328038(o);
    }
    return FUN_00327f90(o, *color);
}
