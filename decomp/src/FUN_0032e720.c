#include "../include/function_names.h"
#include "../include/common.h"

extern s32 debug_print(s32, const char *, ...);
extern const char D_003ECFF8[];

void FUN_0032e720(void *self, u16 code) {
    debug_print(0x40000, D_003ECFF8, code);
}
