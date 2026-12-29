#include "../include/function_names.h"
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

extern void debug_print(s32, char *, ...);
extern void FUN_001a5a30(s32);
extern s32 sceSdRemoteInit(void);
extern void sound_init_spu(void);
extern s32 sceSifAllocIopHeap(s32);
extern void sceSifInitRpc(s32);
extern s32 sceSifBindRpc(RpcClient *, s32, s32);
extern void stream_alloc_buffers(void);
extern void FUN_001a2f90(void);
extern void FUN_001a5570(void);

void FUN_001a2cc8(f32 volume)
{
    s32 i;

    debug_print(8, D_003D3390);
    FUN_001a5a30(1);
    D_003FB07C = 0;
    D_003FB09C = volume;
    if (volume > 1.0f) {
        D_003FB09C = 1.0f;
    }
    if (D_003FB09C < 0.0f) {
        D_003FB09C = 0.0f;
    }
    if (sceSdRemoteInit() == -1) {
        debug_print(8, D_003D33A0);
    }
    sound_init_spu();
    for (i = 0; i < 0x2B; i++) {
        D_006979D8[i].a = 0;
        D_006979D8[i].b = 0;
    }
    if (volume != 2.0f) {
        D_003F7FA8 = sceSifAllocIopHeap(0x1000);
        D_003FB0A0 = sceSifAllocIopHeap(0x1000);
        sceSifInitRpc(0);
    }
    do {
        if (sceSifBindRpc(&D_0069B288, 0x163A5, 0) < 0) {
            debug_print(8, D_003D33C0);
        }
i = 9999;
while (--i != -1) {
}
    } while (D_0069B288.serve == 0);
    stream_alloc_buffers();
    FUN_001a2f90();
    FUN_001a5570();
}
