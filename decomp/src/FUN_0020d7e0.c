#include "../include/function_names.h"
extern char D_003B96C0[];
extern char D_003DBF20[];
extern char D_003DBF30[];
extern char D_003DBF48[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillLeapingFuryKick_construct(Obj *o)
{
    Skill_construct(o, 12, 2, D_003DBF20, D_003DBF30, D_003DBF48);
    o->vt = D_003B96C0;
    o->x368 = 0;
    o->x368 = 0;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x370 = 0;
    return o;
}
