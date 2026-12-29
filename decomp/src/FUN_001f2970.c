#include "../include/function_names.h"
extern char D_003B83D8[];
extern int D_003F736C;
typedef struct { int x0, x4; char *vt; int xC; float x10f; } Obj;
extern void Effect_construct(Obj *, char *);

Obj *Power_EffectMirrorImage_construct(Obj *o, float f, float g, char *actor)
{
    Effect_construct(o, actor);
    *(char * volatile *)&o->vt = D_003B83D8;
    {
        float t = 60.0f;
        f *= t;
        t = (float)D_003F736C;
        o->xC = (int)(f + t);
    }
    o->x10f = g;
    return o;
}
