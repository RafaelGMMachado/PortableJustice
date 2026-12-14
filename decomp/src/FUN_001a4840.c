#include "../include/common.h"

typedef struct {
    u8 pad0[0x3B];
    u8 f3B;
    u8 pad3C[0x14];
} E50;

extern E50 D_00696A10[];

static inline void marca(E50 *e)
{
    e->f3B = 1;
}

void FUN_001a4840(s32 h)
{
    if (h != -1 && (h & 0x8000)) {
        h &= 0xFF;
        marca(&D_00696A10[h]);
    }
}
