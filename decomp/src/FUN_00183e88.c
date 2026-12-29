#include "../include/function_names.h"
typedef int s32;

extern char D_003D1C38[];
extern s32 D_003FAF78;
extern void *D_005EC228[512];
extern char *D_005EBA28[512];

extern void FUN_001881c0(char *);
extern void debug_print(s32, char *, char *);
extern s32 FUN_00183e20(char *, s32);
extern s32 lib_strlen(char *);
extern s32 lib_strcasecmp(char *, char *);

void FUN_00183e88(void *obj, char *name) {
    s32 i;

    debug_print(0x80, D_003D1C38, name);
    FUN_001881c0(name);
    D_003FAF78++;
    i = FUN_00183e20(name, lib_strlen(name));
    while (D_005EBA28[i] != 0 && (D_005EC228[i] != 0 || lib_strcasecmp(D_005EBA28[i], name) != 0)) {
        i = (i + 1) & 0x1FF;
    }
    D_005EBA28[i] = name;
    D_005EC228[i] = obj;
}
