#include "../include/common.h"

typedef struct Act {
    u16 id;
    void *f4;
    struct Act *next;
} Act;

typedef struct {
    char pad0[0x3C];
    void *f3C;
    Act *list;
} Obj327600;

extern void *FUN_0017c778(u32);

static inline void act_init(Act *a, u16 id, Act *next, void *f4) {
    a->next = next;
    a->f4 = f4;
    a->id = id;
}

void FUN_00327600(Obj327600 *self, u16 id) {
    Act *a = FUN_0017c778(sizeof(Act));

    if (a != 0) {
        Act *old = self->list;

        self->list = a;
        act_init(a, id, old, self->f3C);
        self->f3C = 0;
    }
}
