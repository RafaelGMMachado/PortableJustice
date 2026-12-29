#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Node {
    /* 0x00 */ void *data;
    /* 0x04 */ struct Node *next;
} Node;

typedef struct { char pad00[0xA0]; } Shape;

typedef struct {
    char pad00[0x3C];
    /* 0x3C */ void *unk3C;
    char pad40[0x48];
    /* 0x88 */ Shape a;
    /* 0x128 */ Shape b;
    char pad1C8[4];
    /* 0x1CC */ Node *list;
    /* 0x1D0 */ void *unk1D0;
} Morph;

extern void FShape_v31(Shape *s);
extern void FUN_0017c7e8(void *p);
extern void FUN_0017c808(void *p);

void FMorph_v31(Morph *self)
{
    Node *n;

    FShape_v31(&self->a);
    FShape_v31(&self->b);
    n = self->list;
    while (n) {
        Node *p = n;

        n = n->next;
        if (p)
            FUN_0017c7e8(p);
    }
    if (self->unk1D0) {
        FUN_0017c808(self->unk1D0);
        self->unk1D0 = 0;
    }
    if (self->unk3C) {
        FUN_0017c808(self->unk3C);
        self->unk3C = 0;
    }
}
