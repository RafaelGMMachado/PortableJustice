typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32;
typedef struct Item { u8 pad0[6]; u16 flags; u8 pad8[0x14]; } Item;
typedef struct Obj { u8 pad0[0x52]; s16 count; Item *items; } Obj;
s32 FUN_001b4f70(Obj *, s32, s32);

void FUN_001b4ee8(Obj *self) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        if (!(self->items[i].flags & 1)) {
            FUN_001b4f70(self, i, 0);
        }
    }
}
