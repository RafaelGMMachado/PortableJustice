#include "../include/function_names.h"
extern char D_003BB4A8[];
extern char D_003DFBB0[];
extern char D_003DFBC0[];
extern char D_003DFBD0[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillThanaStrike_construct(Obj *o)
{
    Skill_construct(o, 65, 11, D_003DFBB0, D_003DFBC0, D_003DFBD0);
    o->vt = D_003BB4A8;
    o->x368 = 0;
    o->x36C = 0;
    o->x374 = 0;
    o->x370 = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x368 = 1;
    return o;
}
