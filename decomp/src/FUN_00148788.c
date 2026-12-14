#include "../include/common.h"

/* Primeira ocorrência de c na string de u16, ou nulo. */
u16 *FUN_00148788(u16 *s, u16 c)
{
    for (; *s; s++) {
        if (*s == c)
            return s;
    }
    return 0;
}
