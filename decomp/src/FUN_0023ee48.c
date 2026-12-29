#include "../include/function_names.h"
extern char D_003BB410[];
extern char D_003DFAA0[];
extern char D_003DFAB0[];
extern char D_003DFAC0[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillNthDegree_construct(Obj *o)
{
    Skill_construct(o, 66, 11, D_003DFAA0, D_003DFAB0, D_003DFAC0);
    o->vt = D_003BB410;
    o->x368 = 0;
    o->x36C = 0;
    o->x374 = 0;
    o->x370 = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x36C = 1;
    return o;
}
