#include "../include/function_names.h"
extern char D_00575A18[];
extern char D_003CE8E0[];
extern int lib_strcasecmp(char *, char *);
extern int lib_atoi(char *);

int FUN_00167d10(void)
{
    char *p = D_00575A18;

    if (p) {
        if (!p[9])
            return -1;
    } else {
        if (!p[9])
            return -1;
    }
    if (!lib_strcasecmp(p + 9, D_003CE8E0))
        return 0;
    return lib_atoi(p + 0xA);
}
