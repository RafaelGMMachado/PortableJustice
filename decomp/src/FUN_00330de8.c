#include "../include/function_names.h"
typedef int s32;
asm(".extern D_003FA234, 4");
asm(".extern D_003FA238, 4");
asm(".extern D_003FA248, 4");
extern s32 D_003FA234, D_003FA238, D_003FA248;
extern char D_003ED8C8[], D_003ED8D8[];
extern void debug_print(s32, const char *, ...);
extern s32 card_command(s32, s32, s32);
extern s32 FUN_0019a258(void);
extern void FUN_00330d90(void);

void FUN_00330de8(void)
{
    if (D_003FA234) {
        debug_print(0x40000, D_003ED8C8);
        if (card_command(0x14, 0, 0))
            return;
        D_003FA234 = 0;
        if (!FUN_0019a258()) {
            D_003FA248 = card_command(0x17, 0, 0);
            debug_print(0x40000, D_003ED8D8, D_003FA248);
            D_003FA238 = 0;
        } else {
            D_003FA248 = 0;
            D_003FA238 = 1;
            FUN_00330d90();
        }
    }
}
