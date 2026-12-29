#include "../include/function_names.h"
extern char D_003BB080[];
extern char D_003DF3E8[];
extern char D_003DF3F8[];
extern char D_003DF408[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillShockBowShot_construct(Obj *o)
{
    Skill_construct(o, 59, 9, D_003DF3E8, D_003DF3F8, D_003DF408);
    o->vt = D_003BB080;
    o->x368 = 1;
    o->x36C = 0;
    o->x374 = 0;
    o->x364 = 1;
    o->x370 = 0;
    o->x360 = 0;
    return o;
}
