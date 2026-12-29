#include "../include/function_names.h"
extern char D_003B8FF0[];
extern char D_003F8AC0[];
extern char D_003DAD58[];
extern char D_003DAD70[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillColdBreath_construct(Obj *o)
{
    Skill_construct(o, 4, 0, D_003F8AC0, D_003DAD58, D_003DAD70);
    o->vt = D_003B8FF0;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 1;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
