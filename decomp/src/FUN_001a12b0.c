#include "../include/function_names.h"
asm(".extern D_003F7F80, 4");
asm(".extern D_003F7F88, 4");
extern float D_003F7F80;
extern float D_003F7F88;
extern char D_003D3118[];
extern void debug_print(int, char *, int);
extern void stream_set_volume(int, float);
extern void FUN_001a1318(int, int, int);

void FUN_001a12b0(int a, int flags)
{
    debug_print(8, D_003D3118, a);
    flags |= 2;
    stream_set_volume(2, D_003F7F88 * D_003F7F80);
    FUN_001a1318(2, a, flags | 0x20);
}
