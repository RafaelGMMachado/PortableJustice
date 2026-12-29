#include "../include/function_names.h"
extern char D_003B9888[];
extern char D_003DC300[];
extern char D_003DC310[];
extern char D_003DC328[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillLassoCapture_construct(Obj *o)
{
    Skill_construct(o, 25, 3, D_003DC300, D_003DC310, D_003DC328);
    o->vt = D_003B9888;
    o->x368 = 0;
    o->x368 = 0;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 0;
    return o;
}
