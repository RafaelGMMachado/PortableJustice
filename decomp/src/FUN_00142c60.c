/* Integer log2 of a 64-bit value (0 for negative values). */
#ifndef __mips__
#define long long long /* o do console tem 64 bits */
#endif
int FUN_00142c60(long x)
{
    int n = 0;
    if (x < 0)
        return 0;
    x >>= 1;
    while (x != 0) {
        x >>= 1;
        n++;
    }
    return n;
}
