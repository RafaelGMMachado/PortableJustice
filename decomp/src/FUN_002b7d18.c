#include "../include/common.h"

struct O { char pad[0x10]; u8 b10; };

u8 FUN_002b7d18(struct O *o)
{
    if (o->b10 & 1)
        return o->b10;
    return o->b10 & 0xF9;
}
