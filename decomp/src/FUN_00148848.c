/* Compara uma string de 16 bits com uma de 8 bits (como strcmp: -1, 0 ou 1). */
typedef signed char s8;
typedef unsigned short u16;
typedef int s32;

s32 FUN_00148848(const u16 *a, const s8 *b)
{
    if (a == 0)
        return b != 0 ? -1 : 0;
    if (b == 0)
        return 1;
    while (*a != 0 && *b != 0) {
        if ((u16)*b < *a)
            return 1;
        if (*a < (u16)*b)
            return -1;
        a++;
        b++;
    }
    if (*a == (u16)*b)
        return 0;
    return (u16)*b < *a ? 1 : -1;
}
