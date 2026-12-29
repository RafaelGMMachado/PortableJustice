#include "../include/function_names.h"
struct Obj { char pad[0x1000]; char buf[0x30]; };
extern void FUN_00388970(struct Obj *);
extern void lib_memset(void *, int, int);

struct Obj *FUN_00388910(struct Obj *self)
{
    FUN_00388970(self);
    lib_memset(self->buf, 0, 0x30);
    return self;
}
