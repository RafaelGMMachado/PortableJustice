#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef struct { float x, y, z; } V3;

extern void *FUN_0017b380(int size);
extern void ExperienceProp_construct(void *self, V3 *pos, int value, int big);

void FUN_00165dd8(BYREF_PARAM(V3, pos), int amount)
{ BYREF_LOCAL(V3, pos)
    int big = 0;
    int i;

    amount /= 13;
    while (amount > 10) {
        amount -= 5;
        big++;
    }
    for (i = 0; i < amount; i++) {
        ExperienceProp_construct(FUN_0017b380(0xD0), &pos, 13, 0);
    }
    for (i = 0; i < big; i++) {
        ExperienceProp_construct(FUN_0017b380(0xD0), &pos, 65, 1);
    }
}
