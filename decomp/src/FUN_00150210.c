#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Entry {
    char name[0x10];
    s8 used;
    u8 pad11[0xB];
    u8 data[0x14];
    s32 score;
} Entry;

extern s8 D_003FBF4A;
extern char D_003F7468[];
extern Entry D_006D05A0[];

extern s32 lib_strstr(const char *, const char *);
extern void FUN_00166428(void *);

void FUN_00150210(void) {
    s32 best = -1;
    s32 i;

    if (D_003FBF4A) {
        for (i = 0; i < 6; i++) {
            if (!D_006D05A0[i].used && lib_strstr(D_006D05A0[i].name, D_003F7468) == 0) {
                if (best == -1 || D_006D05A0[i].score > D_006D05A0[best].score) {
                    best = i;
                }
            }
        }
    }
    if (best != -1) {
        FUN_00166428(D_006D05A0[best].data);
    }
}
