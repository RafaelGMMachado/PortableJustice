/* Loads the word at +0xC0 of the object pointed to by +0x30. */
#include "../include/function_names.h"
struct T { char p[0xC0]; int v; };
struct O { char p[0x30]; struct T *t; };

int FSprite_v21(struct O *o)
{
    return o->t->v;
}
