#include "../include/function_names.h"
asm(".extern D_003F7F39, 1");
extern void lib_strcpy(char *, char *);
extern void debug_print(int, char *, char *);
extern char D_003D2AE0[];
extern char D_003F7F39;
extern char D_00683340[];

void FUN_0019d6d8(void)
{
    char buf[0xD0];

    if (D_00683340[0] != 0) {
        lib_strcpy(buf, D_00683340);
        D_00683340[0] = 0;
        debug_print(4, D_003D2AE0, buf);
        D_003F7F39 = 0;
    }
}
