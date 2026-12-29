/* Hash de um nome em UTF-16 (minúsculas contam como maiúsculas). Nomes são hipóteses. */
#include "../include/function_names.h"
typedef unsigned short u16;
typedef int s32;

typedef struct {
    s32 unk0;
    const u16 *text;    /* 0x04 */
} FUN_0038ca50_Self;

s32 UnicodeHashKey_v1(FUN_0038ca50_Self *self)
{
    s32 hash = 0;
    const u16 *p;

    for (p = self->text; *p != 0; ) {
        u16 c = *p++;

        if (c >= 0x60)
            c -= 0x28;
        hash = (hash << 3) + (hash >> 28) + c;
    }
    return hash & 0x3FFFFFFF;
}
