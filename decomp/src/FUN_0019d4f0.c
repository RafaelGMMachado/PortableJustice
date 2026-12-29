#include "../include/function_names.h"
#include "../include/common.h"

extern char D_00682340[];
extern s32 lib_strlen(char *);

char *FUN_0019d4f0(s32 n, s32 *out) {
    char *p = D_00682340;
    s32 i = 0;
    while (*p != 0) {
        if (i == n) {
            *out = (p + lib_strlen(p))[1];
            return p;
        }
        i++;
        p += lib_strlen(p) + 2;
    }
    return 0;
}
