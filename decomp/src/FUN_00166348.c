/* Stores a float and passes it to two channels. */
#include "../include/function_names.h"
extern float D_003F7F7C;
extern void stream_set_volume(int, float);

void FUN_00166348(float x)
{
    D_003F7F7C = x;
    stream_set_volume(1, x);
    stream_set_volume(0, x);
}
