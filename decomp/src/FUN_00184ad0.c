#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
s32 lib_strcmp(s8 *, s8 *);
s32 lib_strcpy(s8 *, s8 *);
s8 lib_strlen(s8 *);
extern s8 *D_003FAF7C;
extern s8 *D_003FAF80;

s32 FUN_00184ad0(s8 *arg0) {
    s8 *p;
    s32 n;
    p = D_003FAF7C;
    if (p == 0 || arg0 == 0) {
        return 0;
    }
    if (p != D_003FAF80) {
        do {
            n = *p + 1;
            p++;
            if (*p == *arg0 && lib_strcmp(p, arg0) == 0)
                return p - D_003FAF7C;
            p += n;
        } while (p != D_003FAF80);
    }
    n = lib_strlen(arg0);
    *p = n;
    p++;
    lib_strcpy(p, arg0);
    D_003FAF80 += n + 2;
    return p - D_003FAF7C;
}
