/* g++ 2.95 constructor shape (hypothesis): updates the flag byte. */
#include "../include/function_names.h"
struct Obj { char pad[8]; char *vt; unsigned char flags; };
extern char D_003B38C8[];
extern void Effect_construct(struct Obj *, char *);

struct Obj *EffectAquamanBlock_construct(struct Obj *self, char *actor)
{
    Effect_construct(self, actor);
    self->vt = D_003B38C8;
    self->flags = (self->flags | 1) & 0xF1;
    return self;
}
