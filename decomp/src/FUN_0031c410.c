#include "../include/function_names.h"
asm(".extern D_003FBF54, 4");
typedef int s32;
extern s32 D_003FBF54;
extern void card_command(s32, s32, s32);
extern s32 clock_read(void);
extern void FUN_0031ce30(void);

void FUN_0031c410(s32 msg)
{
    switch (msg) {
    case 0:
        break;
    case 1:
        FUN_0031ce30();
        break;
    case 5:
        D_003FBF54 = clock_read();
        break;
    case 6:
        card_command(24, 0, 0);
        break;
    }
}
