#include "../include/common.h"

typedef struct {
    s32 a;
    s16 b;
    char pad6[0xE];
} Slot;

typedef struct {
    char pad0[0x24];
    s32 serve;
} RpcClient;

extern char D_003D3390[];
extern char D_003D33A0[];
extern char D_003D33C0[];
extern s32 D_003F7FA8;
extern s32 D_003FB07C;
extern f32 D_003FB09C;
extern s32 D_003FB0A0;
extern Slot D_006979D8[];
extern RpcClient D_0069B288;

extern void FUN_00380ec0(s32, char *, ...);
extern void FUN_001a5a30(s32);
extern s32 FUN_003557a0(void);
extern void FUN_001a2820(void);
extern s32 FUN_00352e98(s32);
extern void FUN_003512e8(s32);
extern s32 FUN_00351930(RpcClient *, s32, s32);
extern void FUN_001a29d0(void);
extern void FUN_001a2f90(void);
extern void FUN_001a5570(void);

void FUN_001a2cc8(f32 volume)
{
    s32 i;

    FUN_00380ec0(8, D_003D3390);
    FUN_001a5a30(1);
    D_003FB07C = 0;
    D_003FB09C = volume;
    if (volume > 1.0f) {
        D_003FB09C = 1.0f;
    }
    if (D_003FB09C < 0.0f) {
        D_003FB09C = 0.0f;
    }
    if (FUN_003557a0() == -1) {
        FUN_00380ec0(8, D_003D33A0);
    }
    FUN_001a2820();
    for (i = 0; i < 0x2B; i++) {
        D_006979D8[i].a = 0;
        D_006979D8[i].b = 0;
    }
    if (volume != 2.0f) {
        D_003F7FA8 = FUN_00352e98(0x1000);
        D_003FB0A0 = FUN_00352e98(0x1000);
        FUN_003512e8(0);
    }
    do {
        if (FUN_00351930(&D_0069B288, 0x163A5, 0) < 0) {
            FUN_00380ec0(8, D_003D33C0);
        }
i = 9999;
while (--i != -1) {
}
    } while (D_0069B288.serve == 0);
    FUN_001a29d0();
    FUN_001a2f90();
    FUN_001a5570();
}
