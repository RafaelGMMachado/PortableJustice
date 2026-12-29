#include "../include/common.h"

typedef struct Ent { s32 id; char pad4[8]; f32 value; char pad10[0x60]; } Ent;
typedef struct Row { Ent e[6]; } Row;
typedef struct Obj { char pad0[0x300]; s32 id; } Obj;
extern Row D_006EAC00[2];

f32 FUN_0019f268(Obj *self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Ent *e = D_006EAC00[i].e;
        s32 j;

        for (j = 0; j < 5; j++, e++) {
            s32 id = self->id;

            if (e->id == id) return e->value;
        }
    }
    return 0.0f;
}
