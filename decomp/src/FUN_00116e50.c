#include "../include/function_names.h"
extern volatile int D_003F6F3C;
extern char D_003F6F39;
extern char D_003F6F38;
extern int D_003F6F44;
extern int D_003F6ED4;
asm(".extern D_003F6F3C, 4");
asm(".extern D_003F6F39, 1");
asm(".extern D_003F6F38, 1");
asm(".extern D_003F6F44, 4");
asm(".extern D_003F6ED4, 4");
extern int ReferThreadStatus(int, void *);

void loading_thread_stop(void)
{
    if (D_003F6F3C)
        do {
        } while (D_003F6F3C);
    D_003F6F39 = 1;
    do {
    } while (ReferThreadStatus(D_003F6F44, 0) != 0x10);
    D_003F6F38 = 0;
    D_003F6ED4 = 0;
}
