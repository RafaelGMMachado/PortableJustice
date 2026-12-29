/* Hash do nome sem distinguir maiusculas, em 30 bits. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef int s32;
typedef signed char s8;
typedef unsigned char u8;

typedef struct { s32 pad00; const s8 *name; } FUN_0038c998_Key;

extern const u8 D_003F5A81[];

static inline s32 low(s32 c)
{
    return (D_003F5A81[c] & 1) ? c + 0x20 : c;
}

s32 AnsiHashKey_v1(FUN_0038c998_Key *key)
{
    const s8 *p;
    s32 h = 0;
    s8 c;

    for (p = key->name; *p != 0; ) {
        c = low(*p++);
        if (c >= 0x60)
            c -= 0x28;
        h = ((h << 3) + (h >> 28)) + c;
    }
    return h & 0x3FFFFFFF;
}
