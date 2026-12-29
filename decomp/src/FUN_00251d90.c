#include "../include/function_names.h"
extern char D_003BBC68[];
extern char D_003E1300[];
extern char D_003E1310[];
extern char D_003E1328[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillSGSuperPunch_construct(Obj *o)
{
    Skill_construct(o, 79, 13, D_003E1300, D_003E1310, D_003E1328);
    o->vt = D_003BBC68;
    o->x368 = 0;
    o->x36C = 1;
    o->x360 = 1;
    o->x364 = 0;
    o->x370 = 0;
    return o;
}
