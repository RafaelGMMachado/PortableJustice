#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 pad0[0x48]; u8 kind; } Info;
typedef struct { s32 h; s32 pad4; } Slot;
typedef struct { u8 pad0[0x8C]; Slot slot[4]; u8 padAC[0xC]; } Team;

extern Team D_006C2D60[];
extern s32 D_003F736C;
extern s32 D_003F7F60;
extern s32 D_003A9DE8[];
extern u8 D_003F89D0[];

s32 FUN_001cd0f0(s32);
char *FUN_0019f950(s32);
s32 lib_strcasecmp(void *, void *);
s32 FUN_001aa6d0(void *, void *);
f32 FUN_001ac028(s32, s32, Info *, void *, s32);

static inline s32 level(s32 r) {
    s32 v = r;
    if (D_003F7F60 >= 1 && D_003F7F60 <= 5) v = D_003F7F60;
    return v;
}

s32 FUN_001acb98(void *arg0, void *arg1) {
    s32 i;
    s32 n;
    char *p;
    Info *info;
    s32 r;

    n = FUN_001cd0f0(*(s32 *)((char *)arg0 + 0x368));
    for (i = 0; i < n; i++) {
        p = FUN_0019f950(D_006C2D60[*(s32 *)((char *)arg0 + 0x368)].slot[i].h);
        if (p == 0) continue;
        if (lib_strcasecmp(arg1, p + 0x100) == 0) {
            r = FUN_001aa6d0(&D_006C2D60[*(s32 *)((char *)arg0 + 0x368)], p + 0x100);
            info = (Info *)(p + 0x308);
            if (FUN_001ac028(0, info->kind, info, D_003F89D0, D_003A9DE8[(u8)level(r)])
                > (f32)(s32)((u32)(((D_003F736C * 0x19660D + 0x3C6EF35F) * 0x19660D + 0x3C6EF35F) * 0x19660D + 0x3C6EF35F) >> 16) * 0.000015258789f) {
                return 1;
            }
            break;
        }
    }
    return 0;
}
