#include "../include/function_names.h"
typedef int s32;

extern const char *D_003D51A8[][10];
extern s32 lib_strcasecmp(const char *a, const char *b);

s32 FUN_001aa5a0(s32 row, const char *name) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (lib_strcasecmp(D_003D51A8[row][i], name) == 0)
            return i;
    }
    return 0;
}
