#include "../include/function_names.h"
extern char D_003D7E40[];
extern void debug_print(int, char *);
extern void list_free_all(char *);
extern int FUN_001d2720(char *);

void PlayerStateCasting_v2(char **p)
{
    int o;
    debug_print(0x800000, D_003D7E40);
    list_free_all(*p + 0x1B4);
    o = FUN_001d2720(*p + 0x6F8);
    if (o) {
        int t = *(int *)(o + 0x2C);
        int delta = *(short *)(t + 0x10);
        t = *(int *)(t + 0x14);
        ((void (*)())t)(o + delta);
    }
}
