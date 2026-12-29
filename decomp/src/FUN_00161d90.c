#include "../include/common.h"

struct Cfg {
    s32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    u8 pad38[0x4C];
    u8 f84;
};

extern struct Cfg D_00575278;
extern u8 D_003FA1A0;
extern f32 D_003F72C8;
extern s32 D_003F7360;
extern s32 D_003F7DF8;
extern f32 D_003F7F7C;
extern f32 D_003F7F80;
extern s32 D_003F7F84;
extern f32 D_003F860C;
extern s32 D_003FA9A4;
extern s32 D_003FA9A8;
extern s32 D_003FAC00;
extern s32 D_003FAC04;

extern void FUN_001a1278(void);
extern void FUN_00166348(f32);

void FUN_00161d90(void) {
    D_003F7F7C = D_00575278.fC;
    D_003F7F80 = D_00575278.f8;
    D_003F860C = D_00575278.f10;
    D_003F7F84 = D_00575278.f14;
    D_003F7360 = D_00575278.f28;
    D_003F72C8 = D_00575278.f4;
    D_003F7DF8 = D_00575278.f18;
    D_003FA9A8 = D_00575278.f20;
    D_003FA9A4 = D_00575278.f24;
    D_003FA1A0 = D_00575278.f84;
    D_003FAC00 = D_00575278.f30;
    D_003FAC04 = D_00575278.f34;
    FUN_001a1278();
    FUN_00166348(D_003F7F7C);
}
