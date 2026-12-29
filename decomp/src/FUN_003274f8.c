#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad00[0x2C];
    /* 0x2C */ void *vtbl;
    /* 0x30 */ s64 track;
    /* 0x38 */ void *records;
    /* 0x3C */ void *shapes;
    /* 0x40 */ void *actions;
    /* 0x48 */ s64 unk48;
} Button;

extern char D_003C7A98[];
extern void FCharacter_construct(Button *self, s32 type, u16 id);
extern void FButton_v26(Button *self);

Button *FButton_construct(Button *self, u16 id, s64 track)
{
    FCharacter_construct(self, 8, id);
    self->vtbl = D_003C7A98;
    self->track = track;
    self->shapes = 0;
    self->records = 0;
    self->actions = 0;
    FButton_v26(self);
    self->unk48 = 0;
    return self;
}
