#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

s32 lib_strcasecmp(s32, s32);

struct N { s32 a; s32 b; struct N *next; };

struct N *FUN_0033fee0(struct N **arg0, s32 arg1) {
    struct N *n;
    for (n = *arg0; n != 0; n = n->next) {
        if (n->a == 0) continue;
        if (lib_strcasecmp(n->a, arg1) != 0) continue;
        return n;
    }
    return 0;
}
