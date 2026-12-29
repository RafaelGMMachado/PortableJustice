#include "../include/common.h"

static inline s32 isws(s32 c)
{
    switch (c) {
    case 9:
    case 10:
    case 13:
    case 32:
        return 1;
    default:
        return 0;
    }
}

s32 FUN_001a7368(u16 *s, s32 *out)
{
    s32 val = 0;
    s32 bad = 0;
    s32 neg = 0;
    s32 zero = 0;

    if (s == 0) {
        return 0;
    }
    if (*s == '-') {
        s++;
        neg = 1;
        while (s != 0 && isws(*s)) {
            s++;
        }
    }
    while (*s != 0 && !bad) {
        val *= 10;
        switch (*s - '0') {
        case 0:
            zero = 1;
            break;
        case 1:
            val += 1;
            break;
        case 2:
            val += 2;
            break;
        case 3:
            val += 3;
            break;
        case 4:
            val += 4;
            break;
        case 5:
            val += 5;
            break;
        case 6:
            val += 6;
            break;
        case 7:
            val += 7;
            break;
        case 8:
            val += 8;
            break;
        case 9:
            val += 9;
            break;
        default:
            bad = 1;
            break;
        }
        s++;
    }
    if (val == 0 && !zero) {
        return 0;
    }
    *out = neg ? -val : val;
    return 1;
}
