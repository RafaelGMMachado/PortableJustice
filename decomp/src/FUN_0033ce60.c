#include "../include/function_names.h"
#include "../include/common.h"

struct Obj331158;

typedef struct Obj33ce60 {
    char pad0[0x28];
    s32 unk28;
    void *vtable;
    struct Obj331158 *unk30;
    char unk34[4];
} Obj33ce60;

typedef struct Obj331158 {
    char pad0[0x4C];
    Obj33ce60 *unk4C;
    char pad50[0x6C];
    Obj33ce60 *unkBC;
} Obj331158;

extern void *FCharacter_construct(Obj33ce60 *, s32, s32);
extern void FUN_00329640(void *);
extern void *FUN_0017c778(s32);
extern Obj331158 *FUN_00331158(void *, s32);
extern char D_003C7EB8[];

Obj33ce60 *FSprite_construct_0033ce60(Obj33ce60 *self, u16 a, u16 b) {
    Obj331158 *p;

    FCharacter_construct(self, 3, a);
    self->vtable = D_003C7EB8;
    FUN_00329640(self->unk34);
    p = FUN_00331158(FUN_0017c778(200), b);
    self->unk30 = p;
    p->unkBC = self;
    self->unk28 = 0;
    if (self->unk30 != 0) {
        self->unk30->unk4C = self;
    }
    return self;
}
