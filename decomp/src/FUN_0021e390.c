#include "../include/function_names.h"
extern char D_003B9FE8[];
extern char D_003F8C80[];
extern char D_003F8C88[];
extern char D_003DD168[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillShapeShift_construct(Obj *o)
{
    Skill_construct(o, 39, 1, D_003F8C80, D_003F8C88, D_003DD168);
    o->vt = D_003B9FE8;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x370 = 1;
    o->x374 = 1;
    return o;
}
