#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F6E48, 4");

typedef struct { char pad0[0xC]; s32 held; } Pad;
typedef struct { s32 f0; s32 points; char pad8[0x70]; } Hero;

extern s32 D_003F6E48;
extern u32 D_003F7278;
extern char D_003F6E50[];
extern char *D_003A51F8[];
extern Hero D_003A5CE0[];

extern Pad *pad_input(s32 player);
extern void FUN_00171580(void);
extern s32 lib_sprintf(char *buf, const char *fmt, ...);
extern s32 FUN_001715b0(const char *name);
extern void FUN_001c87a0(s32 a, s32 b);

static inline u32 rnd(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return D_003F7278 >> 16;
}

void FUN_00110f38(void *self, s32 count)
{
    char buf[0x20];
    s32 i, j;

    if (pad_input(0)->held & 8) {
        FUN_00171580();
        for (i = 0; i < count; i++) {
            D_003F6E48 = (D_003F6E48 + 1) % 6;
            lib_sprintf(buf, D_003F6E50, D_003A51F8[D_003F6E48], 7);
            if (FUN_001715b0(buf) == 0) {
                FUN_001c87a0(0, 0xC);
                break; /* com return o laco sai rotacionado */
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            s32 level = rnd() % 6 + 1;

            lib_sprintf(buf, D_003F6E50, D_003A51F8[rnd() % 6], level);
            if (FUN_001715b0(buf) == 0) {
                FUN_001c87a0(0, 0xC);
                break;
            }
        }
        for (j = 0; j < 15; j++)
            D_003A5CE0[j].points = count;
    }
}
