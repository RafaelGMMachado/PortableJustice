#include "../include/function_names.h"
extern char D_003B94F8[];
extern char D_003DBA68[];
extern char D_003DBA78[];
extern char D_003DBA88[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillBatSwarm_construct(Obj *o)
{
    Skill_construct(o, 54, 2, D_003DBA68, D_003DBA78, D_003DBA88);
    o->vt = D_003B94F8;
    o->x368 = 0;
    o->x36C = 1;
    o->x360 = 0;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
