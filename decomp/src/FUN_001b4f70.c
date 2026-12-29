typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct Node { char pad0[0x10]; u16 flags; char pad12[0x12]; } Node;
typedef struct Item { char pad0[0x18]; s16 node; char pad1A[2]; } Item;
typedef struct Obj { char pad0[0x20]; Node *nodes; char pad24[0x30]; Item *items; } Obj;

void FUN_001b4f70(Obj *self, s32 idx, s32 on) {
    if (idx >= 0) {
        if (on != 0) {
            self->nodes[self->items[idx].node].flags &= 0xFFFD;
        } else {
            self->nodes[self->items[idx].node].flags |= 2;
        }
    }
}
