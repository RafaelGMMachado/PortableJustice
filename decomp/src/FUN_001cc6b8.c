#include "../include/common.h"

typedef struct Node { char pad0[0x14]; s32 f14; } Node;
typedef struct Chan {
    Node *node;
    f32 f4;
    s32 f8;
    f32 fC;
    s32 f10;
    f32 f14;
    s32 f18, f1C;
} Chan;
typedef struct Obj {
    char pad0[0xB4];
    Chan ch[4];
    char pad134[0x248];
    s32 f37C;
    char pad380[0x4A8];
    s32 f828;
} Obj;

void FUN_001cc6b8(Obj *self) {
    s32 i;

    self->f828 = 0;
    self->f37C = 0;
    for (i = 1; i < 4; i++) {
        self->ch[i].f14 = self->ch[i].f4 = self->ch[i].fC = 0.0f;
        if (self->ch[i].node != 0) {
            self->ch[i].node->f14 = 0;
            self->ch[i].node = 0;
        }
    }
}
