#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

extern char D_003D1C58[];
extern s32 D_003FAF78;
extern void *D_005EC228[512];

extern s32 FUN_00183e20(char *, s32);
extern s32 lib_strlen(char *);
extern void debug_print(s32, char *, char *);

void FUN_00183f70(void *obj, char *name) {
    s32 i;
    s32 n;
    void **tbl;

    debug_print(0x80, D_003D1C58, name);
    D_003FAF78--;
    i = FUN_00183e20(name, lib_strlen(name));
    tbl = D_005EC228;
    n = 0;
    if (tbl[i] != obj) {
        while (1) {
            n++;
            i = (i + 1) & 0x1FF;
            if (n >= 0x20B)
                return;
            if (tbl[i] == obj)
                break;
        }
    }
    D_005EC228[i] = 0;
}
