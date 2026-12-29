#include "../include/common.h"

asm(".extern D_003FA120, 4");
asm(".extern D_003FA138, 8");
extern s32 D_003FA120;
extern s64 D_003FA138;

void FUN_0032afc0(void) {
    D_003FA120 = 0;
    D_003FA138 = 0;
}
