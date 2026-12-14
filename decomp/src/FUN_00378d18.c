#include "../include/common.h"

s32 FUN_0037caf8(s32 c);

s32 FUN_00378d18(const char *a, const char *b) {
    for (; *a != 0 && FUN_0037caf8(*a) == FUN_0037caf8(*b); a++, b++) {
    }
    return FUN_0037caf8(*(const u8 *)a) - FUN_0037caf8(*(const u8 *)b);
}
