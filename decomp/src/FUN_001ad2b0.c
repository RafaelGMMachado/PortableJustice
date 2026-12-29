#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Slot {
    u8 type;
    u8 quality;
} Slot;

typedef struct Power {
    u8 rank;
    Slot slot[5];
} Power;

typedef struct Hero {
    u8 locked;
    u8 skins;
    u8 newest;
    u8 level;
    s32 points;
    f32 xp;
    f32 next;
    f32 total;
    Power power[9];
} Hero;

extern Hero D_003A5CE0[];
extern u8 D_003A63E8[];
extern f32 FUN_001abd20(s32);
extern void lib_memset(void *, s32, s32);

void FUN_001ad2b0(s32 keep) {
    f32 next;
    s32 i;
    s32 j;
    s32 k;

    if (keep == 0) {
        lib_memset(D_003A63E8, 0, 0x17);
    }
    next = FUN_001abd20(1);
    for (i = 0; i < 15; i++) {
        Hero *h = &D_003A5CE0[i];

        if (keep == 0) {
            h->skins = 0x10;
            h->locked = i >= 7;
        }
        h->newest = 0xFF;
        h->level = 1;
        h->points = 0;
        h->xp = 0.0f;
        h->next = next;
        h->total = 0.0f;
        for (j = 0; j < 9; j++) {
            Power *p = &h->power[j];

            p->rank = j < 3;
            for (k = 0; k < 5; k++) {
                p->slot[k].type = 0;
                p->slot[k].quality = 0;
            }
        }
    }
}
