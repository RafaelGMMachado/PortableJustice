/* FUN_001087f8: solta o bit `h & 0xFFFF` da vaga `h >> 16`; devolve 4 (e grava em D_003F6DE8) se o id e invalido.
   Nomes sao hipoteses. */

asm(".extern D_003F6DE8, 4");

#include "../include/common.h"

struct Bit { s16 mask; u8 flags; u8 pad; u32 x4; };

struct Ent { u8 pad[0x18]; struct Bit bit[4]; };

extern s32 D_003F6DE8;

s32 FUN_001087f8(struct Ent *l, u32 h)
{
    s32 idx = h >> 16;
    s32 mask = h & 0xFFFF;
    s32 ok;

    if (idx >= 4) {
    fail:
        D_003F6DE8 = 4;
        return 4;
    }
    ok = 0;
    if (mask != 0)
        ok = ((mask - 1) & mask) == 0;
    if (!ok)
        goto fail;
    if (l->bit[idx].mask & mask)
        l->bit[idx].mask ^= mask;
    return 0;
}
