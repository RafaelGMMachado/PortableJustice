#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

asm(".extern D_003F8360, 4");
asm(".extern D_003F8364, 4");

extern s32 D_003F8360;
extern s32 D_003F8364;
extern struct E { char pad[4]; char v[3]; char p2[9]; } D_003A6460[];
void heap_free(s32);

void FUN_001ad688(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 22; i++) {
        for (j = 0; j < 3; j++) {
            D_003A6460[i].v[j] = 0;
        }
    }
    if (D_003F8360 != 0) {
        heap_free(D_003F8360);
        D_003F8360 = 0;
    }
    D_003F8364 = 0;
}
