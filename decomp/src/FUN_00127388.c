#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj {
    char pad0[8];
    char *vt;
    void *actor;
    s32 table[0x34];
} Obj;

extern char D_003B4B90[];
extern void Effect_construct(Obj *, void *);
extern void EffectHyperCube_destroy(Obj *, s32);

Obj *EffectHyperCube_construct(Obj *self, void *actor)
{
    Effect_construct(self, actor);
    self->actor = actor;
    self->vt = D_003B4B90;
    if (actor == 0) {
        if (self != 0)
            EffectHyperCube_destroy(self, 3);
    } else {
        self->table[0] = 14;
        self->table[1] = 3;
        self->table[2] = 12;
        self->table[3] = 15;
        self->table[4] = 14;
        self->table[5] = 5;
        self->table[6] = 11;
        self->table[7] = 15;
        self->table[8] = 4;
        self->table[9] = 12;
        self->table[10] = 11;
        self->table[11] = 6;
        self->table[12] = 4;
        self->table[13] = 6;
        self->table[14] = 5;
        self->table[15] = 3;
        self->table[16] = 6;
        self->table[17] = 5;
        self->table[18] = 13;
        self->table[19] = 1;
        self->table[20] = 2;
        self->table[21] = 16;
        self->table[22] = 1;
        self->table[23] = 2;
        self->table[24] = 9;
        self->table[25] = 16;
        self->table[26] = 10;
        self->table[27] = 10;
        self->table[28] = 1;
        self->table[29] = 7;
        self->table[30] = 7;
        self->table[31] = 13;
        self->table[32] = 8;
        self->table[33] = 8;
        self->table[34] = 2;
        self->table[35] = 9;
        self->table[36] = 16;
        self->table[37] = 14;
        self->table[38] = 1;
        self->table[39] = 15;
        self->table[40] = 13;
        self->table[41] = 11;
        self->table[42] = 2;
        self->table[43] = 12;
        self->table[44] = 8;
        self->table[45] = 6;
        self->table[46] = 10;
        self->table[47] = 5;
        self->table[48] = 7;
        self->table[49] = 4;
        self->table[50] = 9;
        self->table[51] = 3;
    }
    return self;
}
