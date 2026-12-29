#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Sub32e650 {
    char pad0[0x7C];
    s32 unk7C;
    char pad80[0xC];
    void *unk8C;
} Sub32e650;

typedef struct Node33ce60 {
    char pad0[0x30];
    Sub32e650 *unk30;
} Node33ce60;

typedef struct Obj32e650 {
    char pad0[8];
    Sub32e650 *unk8;
    char padC[4];
    Node33ce60 *unk10;
    char pad14[6];
    u16 unk1A;
    char pad1C[0x10];
    u8 *base;
    s64 pos;
} Obj32e650;

extern void FUN_0032aea8(Obj32e650 *);
extern void *FUN_0017c778(s32);
extern Node33ce60 *FSprite_construct_0033ce60(void *, u16, u16);
extern void FUN_003282c8(Obj32e650 *, Node33ce60 *);
extern void FUN_0032e748(Obj32e650 *);

static inline u16 read16(Obj32e650 *o) {
    u8 *p = o->base + (s32) o->pos;

    o->pos += 2;
    return p[0] | (p[1] << 8);
}

void FUN_0032e650(Obj32e650 *self) {
    u16 a;
    u16 b;

    FUN_0032aea8(self);
    a = read16(self);
    b = read16(self);
    if (b != 0) {
        Node33ce60 *n = FSprite_construct_0033ce60(FUN_0017c778(0x50), a, b);
        Sub32e650 *s;

        self->unk10 = n;
        FUN_003282c8(self, n);
        s = n->unk30;
        s->unk7C = self->unk1A;
        s->unk8C = self;
        self->unk8 = s;
        FUN_0032e748(self);
    }
}
