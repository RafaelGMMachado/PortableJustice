/* Lê `n` bits e estende o sinal. Nomes são hipóteses. */
#include "../include/common.h"

extern u64 FUN_0032af18(void *stream, s64 n);

s64 FUN_0032aeb8(void *stream, s64 n)
{
    s64 value;

    value = FUN_0032af18(stream, n);
    if ((s32)((value >> (s32)(n - 1)) & 1))
        value |= (s64)-1 << (s32)n;
    return value;
}
