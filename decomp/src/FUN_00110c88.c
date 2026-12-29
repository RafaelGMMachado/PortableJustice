#include "../include/function_names.h"
#include "../include/common.h"

struct G {
    char p0[0xC];
    f32 fC;
    f32 f10;
    char p14[0x6C - 0x14];
    void *p6C;
    char p70[0xC4 - 0x70];
    f32 fC4;
    f32 fC8;
    char pCC[0x124 - 0xCC];
    void *p124;
};
extern struct G D_006C2D60;
extern s64 actor_get_flags(void *a0);

void FUN_00110c88(u8 *arg0, s32 arg1) {
    if (arg1 != 0) {
        *arg0 |= 2;
        if (D_006C2D60.p6C != 0 && !(actor_get_flags(D_006C2D60.p6C) & 0x800000)) {
            D_006C2D60.fC = D_006C2D60.f10;
        }
        if (D_006C2D60.p124 != 0 && !(actor_get_flags(D_006C2D60.p124) & 0x800000)) {
            D_006C2D60.fC4 = D_006C2D60.fC8;
        }
    } else {
        *arg0 &= 0xFD;
    }
}
