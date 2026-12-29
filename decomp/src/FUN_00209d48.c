#include "../include/function_names.h"
extern char D_003B9628[];
extern char D_003DBD28[];
extern char D_003DBD38[];
extern char D_003DBD50[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillGrappleClaw_construct(Obj *o)
{
    Skill_construct(o, 10, 2, D_003DBD28, D_003DBD38, D_003DBD50);
    o->vt = D_003B9628;
    o->x368 = 1;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
