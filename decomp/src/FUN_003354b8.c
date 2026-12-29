#include "../include/function_names.h"
#include "../include/common.h"

extern char *lib_strchr(char *, s32);
extern void lib_strcpy(char *, const char *);

void FUN_003354b8(void *self, char (*out)[0x20], s32 n, char *s) {
    s32 i;
    char *p;

    for (i = 0; i < n; i++) {
        while (*s == ' ') {
            s++;
        }
        p = lib_strchr(s, ',');
        if (p) {
            *p = 0;
        }
        lib_strcpy(out[i], s);
        if (p) {
            s = p + 1;
            *p = ',';
        }
    }
}
