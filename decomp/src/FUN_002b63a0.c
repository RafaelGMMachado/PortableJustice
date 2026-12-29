#include "../include/function_names.h"
struct T { float a; float b; int c; };
struct O { char *vt; int arg; char pad[0x80]; char b88; char b89; struct T t; };
extern char D_003C3788[];
extern void ISteering_construct_003941a8(struct O *);
extern void FUN_002b6a98(struct O *);

struct O *StandardSteering_construct_002b63a0(struct O *self, int arg)
{
    struct T *t;
    ISteering_construct_003941a8(self);
    self->vt = D_003C3788;
    t = &self->t;
    self->arg = arg;
    t->a = 10000.0f;
    self->b88 = 0;
    self->b89 = 0;
    t->b = -10000.0f;
    t->c = 0;
    FUN_002b6a98(self);
    return self;
}
