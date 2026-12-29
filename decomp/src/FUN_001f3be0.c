#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VT1f3be0 {
    char pad0[0xA8];
    s16 delta;
    s16 padAA;
    void (*fn)(void *, s32);
} VT1f3be0;

typedef struct O1f3be0 {
    char pad0[8];
    VT1f3be0 *vt;
    s32 fC;
    s32 f10;
    char pad14[0x38 - 0x14];
    char f38[1];
} O1f3be0;

extern void Power_GlowOscillator_v2(void *);
extern void FUN_001f61d8(void *, s32, s32);

s32 Power_EffectSwapPlayer_v2(O1f3be0 *o) {
    s32 d;
    o->fC = o->fC + 1;
    Power_GlowOscillator_v2(o->f38);
    if (o->fC >= o->f10) {
        if (o != 0)
            o->vt->fn((char *)o + o->vt->delta, 3);
        return 0;
    }
    d = o->f10 - o->fC;
    if (d < 0x3C) {
        s32 a = 0x41 - d;
        FUN_001f61d8(o->f38, a, a + 5);
    }
    return 1;
}
