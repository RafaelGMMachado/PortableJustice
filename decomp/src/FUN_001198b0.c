/* Counts consecutive used slots (hypothesis). */
#include "../include/common.h"

extern u64 D_003A5450[2];  /* no PC, unsigned long tem 32 bits */
extern int FUN_00119840(int);

int FUN_001198b0(void)
{
    int n;
    int i;
    if (D_003A5450[0] == (u64)0xFFFFFFFFU && D_003A5450[1] == D_003A5450[0])
        return 0x30;
    n = 1;
    for (i = 1; i < 0x30; i++) {
        if (!FUN_00119840(i))
            break;
        n++;
    }
    return n;
}
