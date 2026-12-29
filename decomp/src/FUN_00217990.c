#include "../include/function_names.h"
extern char D_003B9A50[];
extern char D_003F8C20[];
extern char D_003DC7B0[];
extern char D_003DC7C0[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillPowerKick_construct(Obj *o)
{
    Skill_construct(o, 32, 3, D_003F8C20, D_003DC7B0, D_003DC7C0);
    o->vt = D_003B9A50;
    o->x368 = 1;
    o->x36C = 1;
    o->x360 = 1;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
