#include "../include/function_names.h"
extern char D_003BB968[];
extern char D_003E0640[];
extern char D_003E0650[];
extern char D_003E0668[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillBCScream_construct(Obj *o)
{
    Skill_construct(o, 75, 14, D_003E0640, D_003E0650, D_003E0668);
    o->vt = D_003BB968;
    o->x368 = 1;
    o->x36C = 1;
    o->x374 = 0;
    o->x370 = 0;
    o->x360 = 1;
    o->x364 = 1;
    return o;
}
