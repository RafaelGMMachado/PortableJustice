#include "../include/function_names.h"
extern char D_003B64C8[];
extern int D_003F786C;
extern char D_003F7E90;
extern void HUDMessage_destroy(char *, int);

void HUDPauseMessage_destroy(char *self, int flags)
{
    *(char **)(self + 0x64C) = D_003B64C8;
    if (*(int *)(self + 0xDE8)) {
        D_003F786C = 0;
        D_003F7E90 = 0;
    }
    HUDMessage_destroy(self, flags);
}
