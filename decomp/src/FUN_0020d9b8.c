#include "../include/common.h"

asm(".extern D_003F8B80, 4");
extern s32 D_003F8B80;

f32 FUN_0020d9b8(void) {
    f32 t = 0.0f;

    switch (D_003F8B80) {
    case 0:
        t = 0.083333336f;
        break;
    case 1:
        t = 0.6333333f;
        break;
    case 2:
        t = 1.1166667f;
        break;
    }
    if (++D_003F8B80 >= 3) {
        D_003F8B80 = 0;
    }
    return t;
}
