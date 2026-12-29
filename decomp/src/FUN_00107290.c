#include "../include/common.h"

struct Ref { char pad[0x14]; void *back; };
struct Slot { struct Ref *ref; char p4[0x14]; s16 time; char p1a[6]; };
struct O { s32 x0; s8 first; s8 count; s16 flags; s32 x8; struct Slot s[1]; };

void FUN_00107290(struct O *o)
{
    s32 i;

    for (i = o->first; i < o->count; i++) {
        if (o->s[i].ref) {
            o->s[i].time = 0;
            o->s[i].ref->back = 0;
            o->s[i].ref = 0;
        }
    }
}
