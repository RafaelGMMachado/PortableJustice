#include "../include/function_names.h"
extern char D_003B9758[];
extern char D_003DC0E8[];
extern char D_003DC0F8[];
extern char D_003DC108[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillTakeDown_construct(Obj *o)
{
    Skill_construct(o, 13, 2, D_003DC0E8, D_003DC0F8, D_003DC108);
    o->vt = D_003B9758;
    o->x368 = 0;
    o->x368 = 0;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x370 = 0;
    return o;
}
