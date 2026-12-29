#include "../include/function_names.h"
extern char D_003B97F0[];
extern char D_003DC190[];
extern char D_003F8B98[];
extern char D_003DC1A0[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillFlyingCharge_construct(Obj *o)
{
    Skill_construct(o, 17, 3, D_003DC190, D_003F8B98, D_003DC1A0);
    o->vt = D_003B97F0;
    o->x368 = 1;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
