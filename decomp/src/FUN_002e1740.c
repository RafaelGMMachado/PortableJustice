#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;

extern s32 FUN_002e1878(void *, s32, s32, s32);
extern void FUN_002e1a38(V3 *, void *, s32, s32);
extern void *FUN_0017b380(s32);
extern void DarkseidFireTower_construct(void *, V3 *, f32, f32, f32, f32);
extern void FUN_001a5a38(char *, char *, V3 *, f32);
extern char D_003E7EB0[];
extern char D_003E7EC0[];
extern char D_003E7ED8[];

void FUN_002e1740(void *self, s32 arg)
{
    s32 row;
    s32 col;
    V3 pos;

    for (row = 0; row < 11; row++) {
        s32 found = 0;

        for (col = 0; col < 8; col++) {
            if (FUN_002e1878(self, col, row, arg)) {
                found = 1;
                FUN_002e1a38(&pos, self, col, row);
                DarkseidFireTower_construct(FUN_0017b380(0x90), &pos, 0.0f, 0.33f, 1.5f, 0.33f);
            }
        }
        if (found) {
            FUN_002e1a38(&pos, self, 4, row);
            FUN_001a5a38(D_003E7EB0, D_003E7EC0, &pos, 1.0f);
            FUN_001a5a38(D_003E7EB0, D_003E7ED8, &pos, 1.0f);
        }
    }
}
