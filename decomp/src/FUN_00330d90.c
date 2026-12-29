#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef int s64 __attribute__((mode(DI)));
extern char D_003ED8B8[];
extern s32 D_003FA224, D_003FA228, D_003FA234, D_003FA238;
extern s8 D_003FA818;
asm(".extern D_003FA818, 16");
asm(".extern D_003FA224, 4");
asm(".extern D_003FA228, 4");
asm(".extern D_003FA234, 4");
asm(".extern D_003FA238, 4");
void debug_print(s32, char *);
void FUN_0014fe18(void);
void FUN_003303e8(s32);

void FUN_00330d90(void) {
    debug_print(0x40000, D_003ED8B8);
    D_003FA238 = 1;
    D_003FA224 = D_003FA228;
    D_003FA234 = 0;
    if (D_003FA818 == 0)
        FUN_0014fe18();
    FUN_003303e8(-1);
}
