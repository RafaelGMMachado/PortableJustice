#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7F94, 4");

struct Entry { s32 x0; u16 flags; u8 p6[14]; };
extern struct Entry D_006979D8[];
extern s32 D_003F7F94;
extern char D_003D3628[];
void debug_print(s32, void *, ...);

s32 FUN_001a4320(void)
{
    s32 i = 0;

    do {
        if (i++ >= 0x2C) {
            debug_print(8, D_003D3628);
            return -1;
        }
        D_003F7F94++;
        if (D_003F7F94 >= 0x2B)
            D_003F7F94 = 0;
    } while (D_006979D8[D_003F7F94].flags & 5);
    return D_003F7F94;
}
