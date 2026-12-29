#include "../include/function_names.h"
extern char D_003B8320[];
extern int D_003F736C;
typedef struct { int x0, x4; char *vt; int xC; int x10; float x14; int x18; } Obj;
extern void Effect_construct(Obj *, char *);

Obj *Power_EffectStanceOfSteel_construct(Obj *o, float f, float g, char *actor)
{
    Effect_construct(o, actor);
    *(char * volatile *)&o->vt = D_003B8320;
    o->xC = (int)(f * 60.0f + (float)D_003F736C);
    o->x10 = -1;
    o->x14 = g;
    o->x18 = 0;
    return o;
}
