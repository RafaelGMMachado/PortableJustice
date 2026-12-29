#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Contour {
    char pad00[0x40];
    /* 0x40 */ struct Contour *next;
} Contour;

typedef struct {
    char pad00[0x70];
    /* 0x70 */ void *unk70;
    /* 0x74 */ void *unk74;
    /* 0x78 */ Contour *head;
    /* 0x7C */ Contour *tail;
} Shape;

extern void FUN_0033b670(Contour *c);
extern void FUN_0017c7e8(void *p);

void FShape_v31(Shape *self)
{
    Contour *p, *n;

    n = self->head;
    while (n) {
        p = n;
        asm("" : "=r"(p) : "0"(p));
        n = p->next;
        FUN_0033b670(p);
        FUN_0017c7e8(p);
    }
    self->head = 0;
    self->tail = 0;
    self->unk70 = 0;
    self->unk74 = 0;
}
