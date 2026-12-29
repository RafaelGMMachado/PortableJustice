#include "../include/function_names.h"
#include "../include/common.h"
asm(".extern D_003F73D8, 4");
asm(".extern D_003F73DC, 4");

typedef struct Blk {
    char pad0[0x3E0];
    u32 f3E0;
    char pad3E4[8];
    u32 f3EC;
    struct Blk *f3F0;
    char pad3F4[0xC];
} Blk;

typedef struct Res {
    char pad0[8];
    s32 f8;
} Res;

extern char D_003CBBE8[];
extern char D_003F73E8[];
extern void *lump_get(char *a0);
extern Res *lump_find_entry(void *, char *, s32);
extern void lib_memset(void *, s32, s32);
extern s32 D_003F73D8;
extern s32 D_003F73DC;
extern Blk *D_003FAAEC;
extern Blk D_00561A50[];
extern char D_00571A50[];

void floor_sprites_init(void) {
    s32 i;
    s32 t;

    D_003F73D8 = 0;
    lib_memset(D_00561A50, 0, 0x10000);
    for (i = 0; i < 0x3F; i++) {
        D_00561A50[i].f3F0 = &D_00561A50[i + 1];
    }
    D_00561A50[i].f3F0 = 0;
    D_003FAAEC = D_00561A50;
    lib_memset(D_00571A50, 0, 0xE10);
    t = (0x4000 - ((lump_find_entry(lump_get(D_003F73E8), D_003CBBE8, 1)->f8 + 0xF) >> 4 << 4)) >> 3;
    for (i = 0; i < 0x40; i++) {
        D_00561A50[i].f3E0 = 0x11000000;
        D_00561A50[i].f3EC = (t + 2) | 0x14000000;
    }
    D_003F73DC = 0;
}
