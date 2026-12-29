#include "../include/function_names.h"
extern char D_003F7BD8;
extern char D_003F7BC1;
extern int D_003F7BD0;
extern int D_003F7BD4;
extern void sceCdStResume(void);
extern void sceCdStStop(void);
asm(".extern D_003F7BD8, 1");
asm(".extern D_003F7BC1, 1");
asm(".extern D_003F7BD0, 4");
asm(".extern D_003F7BD4, 4");

void FUN_00176508(void)
{
    if (D_003F7BD8) {
        sceCdStResume();
        D_003F7BD8 = 0;
        D_003F7BC1 = 1;
    }
    sceCdStStop();
    D_003F7BC1 = 0;
    D_003F7BD0 = 0;
    D_003F7BD4 = 0;
}
