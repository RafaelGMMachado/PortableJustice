#include "../include/function_names.h"
typedef int s32;
typedef struct { char name[16]; char *path; s32 flags; s32 size; s32 extra; char pad[8]; } Stage;
extern char D_003D04C0[], D_003D04F0[], D_003D0508[], D_003D0518[], D_003D0528[];
extern s32 D_003F7B28;
extern Stage D_005ADA50[];
void debug_print(int a0, const char *a1, ...);
asm(".extern D_003F7B28, 4");

s32 FUN_00176a40(void)
{
    s32 i, total = 0;

    debug_print(0x20, D_003D04C0);
    for (i = 0; i < D_003F7B28; i++) {
        if (D_005ADA50[i].flags & 1)
            debug_print(0x20, D_003D04F0, &D_005ADA50[i], D_005ADA50[i].size >> 10, D_005ADA50[i].path);
        else
            debug_print(0x20, D_003D0508, &D_005ADA50[i], D_005ADA50[i].size >> 10);
        if (D_005ADA50[i].extra != 0)
            debug_print(0x20, D_003D0518, D_005ADA50[i].extra >> 10);
        total += D_005ADA50[i].size;
    }
    debug_print(0x20, D_003D0528, total >> 10);
    return total;
}
