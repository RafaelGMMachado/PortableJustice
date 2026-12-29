#include "../include/function_names.h"
asm(".extern D_003F7F80, 4");
extern float D_003F7F80;
extern float D_003F7F88;
extern int stream_state(int);
extern void stream_set_volume(int, float);

void FUN_001a1278(void)
{
    if (stream_state(2) & 0x20)
        stream_set_volume(2, D_003F7F88 * D_003F7F80);
}
