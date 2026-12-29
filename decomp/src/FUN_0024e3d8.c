#include "../include/function_names.h"
extern char D_003BBB38[];
extern char D_003E0EE0[];
extern char D_003E0EF0[];
extern char D_003E0F08[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillSGFlyingStrike_construct(Obj *o)
{
    Skill_construct(o, 77, 13, D_003E0EE0, D_003E0EF0, D_003E0F08);
    o->vt = D_003BBB38;
    o->x368 = 0;
    o->x36C = 1;
    o->x360 = 1;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
