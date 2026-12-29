#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
void FUN_0016c418(char *, int);
void handle_set(char *, char *);
s32 lib_strncpy(char *, char *, s32);
s32 lib_strcasecmp(char *, char *);

void FUN_0016c778(char *arg0, char *arg1) {
    char *temp_s2;

    if ((arg1 == 0) || (temp_s2 = arg0 + 0x768, (*arg1 == 0))) {
        arg0[0x768] = 0;
        handle_set(arg0 + 0x7AC, 0);
        return;
    }
    if (lib_strcasecmp(arg1, temp_s2) != 0) {
        lib_strncpy(temp_s2, arg1, 0x40);
        FUN_0016c418(arg0, 1);
    }
}
