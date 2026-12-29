#include "../include/function_names.h"
extern char D_003B9920[];
extern char D_003F8BB8[];
extern char D_003DC418[];
extern char D_003DC428[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillLassoSpin_construct(Obj *o)
{
    Skill_construct(o, 26, 3, D_003F8BB8, D_003DC418, D_003DC428);
    o->vt = D_003B9920;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x374 = 1;
    return o;
}
