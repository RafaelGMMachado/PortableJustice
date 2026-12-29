#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 m[6]; } Matrix;
typedef struct { s16 delta; s16 index; void (*fn)(); } VEnt;

typedef struct {
    char pad00[0x2C];
    /* 0x2C */ VEnt *vtbl;
} Item;

typedef struct Record {
    /* 0x00 */ s32 states;
    /* 0x04 */ Item *item;
    char pad08[8];
    /* 0x10 */ Matrix matrix;
    /* 0x28 */ void *color;
    /* 0x2C */ struct Record *next;
} Record;

typedef struct {
    char pad00[0x38];
    /* 0x38 */ Record *records;
    char pad3C[0x24];
    /* 0x60 */ s32 state;
    /* 0x64 */ s32 drawState;
    /* 0x68 */ s32 lastState;
} Button;

extern Matrix FUN_003296c0(Matrix *a, Matrix *b);

void FButton_v24(Button *self, void *target, Matrix *m, void *color)
{
    Record *r;

    for (r = self->records; r; r = r->next) {
        if (r->item && (r->states & self->drawState)) {
            Matrix t = FUN_003296c0(m, &r->matrix);
            VEnt *e = &r->item->vtbl[24];

            e->fn((char *)r->item + e->delta, target, &t, color ? color : r->color);
            if (self->lastState != self->state) {
                e = &r->item->vtbl[26];
                e->fn((char *)r->item + e->delta);
            }
        }
    }
}
