#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Blk { s32 w[14]; } Blk;

extern s32 D_003F7B04;
asm(".extern D_003F7B04, 4");
extern Blk D_00576068;
extern Blk D_005760A0;
extern void task_transformSceneLight(void);

void FUN_00172d10(void) {
    if (D_003F7B04 > 0) {
        D_003F7B04 -= 1;
        D_00576068 = D_005760A0;
        task_transformSceneLight();
    }
}
