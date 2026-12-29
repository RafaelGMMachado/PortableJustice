#include "../include/function_names.h"
extern unsigned int D_003F727C;

unsigned int script_getRand(void)
{
    D_003F727C = D_003F727C * 0x19660D + 0x3C6EF35F;
    return D_003F727C >> 16;
}
