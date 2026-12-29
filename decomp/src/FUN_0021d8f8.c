#include "../include/function_names.h"
extern char D_003B9F50[];
extern char D_003DD060[];
extern char D_003DD070[];
extern char D_003DD088[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillPsychicPulse_construct(Obj *o)
{
    Skill_construct(o, 24, 1, D_003DD060, D_003DD070, D_003DD088);
    o->vt = D_003B9F50;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 1;
    return o;
}
