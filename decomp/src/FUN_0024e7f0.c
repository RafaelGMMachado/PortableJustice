#include "../include/function_names.h"
extern char D_003BBBD0[];
extern char D_003E1170[];
extern char D_003E1180[];
extern char D_003E1198[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillSGHeatVision_construct(Obj *o)
{
    Skill_construct(o, 76, 13, D_003E1170, D_003E1180, D_003E1198);
    o->vt = D_003BBBD0;
    o->x368 = 1;
    o->x36C = 0;
    o->x360 = 1;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
