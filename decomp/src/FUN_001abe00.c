#include "../include/common.h"

struct FUN_001abe00_Power
{
    u8 value;
    u8 pad01[0x0A];
};

struct FUN_001abe00_Hero
{
    u8 pad00[0x14];

    struct FUN_001abe00_Power powers[9];

    u8 pad77;
};

typedef char FUN_001abe00_CheckPower[
    (sizeof(struct FUN_001abe00_Power) == 0x0B) ? 1 : -1
];

typedef char FUN_001abe00_CheckHero[
    (sizeof(struct FUN_001abe00_Hero) == 0x78) ? 1 : -1
];

extern struct FUN_001abe00_Hero D_003A5CE0[];

void FUN_001abe00(s32 a, s32 b)
{
    s32 i;

    i = 0;

    do
    {
        D_003A5CE0[a].powers[i].value = (u8)b;

        i++;

    } while (i < 9);
}
