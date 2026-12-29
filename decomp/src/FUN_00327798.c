#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 delta; s16 index; void (*fn)(); } VEnt;

typedef struct {
    char pad00[0x2C];
    /* 0x2C */ VEnt *vtbl;
} Item;

typedef struct Record {
    /* 0x00 */ s32 states;
    /* 0x04 */ Item *item;
    char pad08[0x24];
    /* 0x2C */ struct Record *next;
} Record;

typedef struct {
    char pad00[0x38];
    /* 0x38 */ Record *records;
    char pad3C[0x28];
    /* 0x64 */ s32 state;
} Button;

void FButton_v25(Button *self)
{
    Record *r;

    for (r = self->records; r; r = r->next) {
        if (r->item && (r->states & self->state)) {
            VEnt *e = &r->item->vtbl[25];

            e->fn((char *)r->item + e->delta);
        }
    }
}
