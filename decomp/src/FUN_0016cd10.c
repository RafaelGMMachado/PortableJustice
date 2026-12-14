#include "../include/common.h"

typedef struct Item {
    char active;
    char pad1[0x97];
} Item;

typedef struct Owner {
    char pad0[0xC08];
    Item items[3];
    char padDD0[0x14];
    s32 count;
} Owner;

static inline Item *first_item(Owner *o) {
    return o->items;
}

Item *FUN_0016cd10(Owner *o, s32 i) {
    if (i < 0 || i >= o->count) {
        return 0;
    }
    if (!o->items[i].active) {
        return 0;
    }
    return first_item((Owner *) ((char *) o + i * sizeof(Item)));
}
