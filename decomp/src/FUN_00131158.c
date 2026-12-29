/* g++ 2.95 constructor shape (hypothesis): updates the flag byte. */
#include "../include/function_names.h"
struct Obj { char pad[8]; char *vt; unsigned char flags; };
extern char D_003B3AF0[];
extern void Effect_construct(struct Obj *, char *);

struct Obj *EffectManhunterBlock_construct(struct Obj *self, char *actor)
{
    Effect_construct(self, actor);
    self->vt = D_003B3AF0;
    self->flags = (self->flags | 1) & 0xF1;
    return self;
}
