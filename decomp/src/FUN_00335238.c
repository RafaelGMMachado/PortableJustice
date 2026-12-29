#include "../include/common.h"

/* zera o campo de 64 bits em +0x70. s64 do common.h = long no ee-gcc (64 bits);
 * `long long` no ee-gcc tem 128 bits e gera por/sq. */
void FUN_00335238(void *arg0)
{
    *(s64 *) ((u8 *) arg0 + 0x70) = 0;
}
