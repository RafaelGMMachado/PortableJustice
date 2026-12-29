#include "../include/function_names.h"
typedef struct O {
    char pad0[0x64];
    float f64;
    char pad68[8];
    int f70;
} O;

extern void FUN_003216f8(O *);
extern void FUN_00321728(O *);
extern void FUN_00321a88(O *);

void SteamVent_v23(O *o)
{
    o->f64 += 1.0f / 60.0f;
    if (o->f70 == 0) {
        FUN_003216f8(o);
    } else if (o->f70 == 1) {
        FUN_00321728(o);
    } else if (o->f70 == 2) {
        FUN_00321a88(o);
    }
}
