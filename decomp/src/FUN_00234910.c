#include "../include/function_names.h"
extern char D_003BAD88[];
extern char D_003DE990[];
extern char D_003DE9A0[];
extern char D_003DE9B8[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillSledgeHammer_construct(Obj *o, int arg1, int arg2)
{
    Skill_construct(o, arg1, arg2, D_003DE990, D_003DE9A0, D_003DE9B8);
    o->vt = D_003BAD88;
    o->x368 = 1;
    o->x36C = 1;
    o->x360 = 0;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
