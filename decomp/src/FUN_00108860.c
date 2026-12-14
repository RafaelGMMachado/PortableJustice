asm(".extern D_003F6DE8, 4");
#include "../include/common.h"

extern s32 D_003F6DE8;
struct Bit { s16 mask; u8 flags; u8 pad; u32 x4; };
struct Ent { u8 pad[0x18]; struct Bit bit[4]; };
struct Slot { struct Ent *list; u8 pad[0x1C]; };
struct SlotList { u8 pad[4]; s8 count; u8 pad2[3]; struct Slot slot[1]; };

s32 FUN_00108860(struct SlotList *l, struct Ent *key, u32 h, s32 clear)
{
    s32 idx = h >> 16;
    s32 mask = h & 0xFFFF;
    s32 ok, found, i;
    struct Slot *p;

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
    found = 0;
    for (i = l->count - 1; i >= 0; i--) {
        p = &l->slot[i];
        if (p->list == key) {
            found = 1;
            if ((p->list->bit[idx].flags & 1) && (p->list->bit[idx].mask & mask)) {
                if (clear)
                    p->list->bit[idx].mask ^= mask;
                return 0;
            }
        }
    }
    if (!found) {
        D_003F6DE8 = 3;
        return 3;
    }
    D_003F6DE8 = 2;
    return 2;
}
