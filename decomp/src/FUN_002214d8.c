#include "../include/function_names.h"
extern char D_003BA288[];
extern char D_003F8CB8[];
extern char D_003DD3E8[];
extern char D_003F8CC0[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillHeal_construct(Obj *o)
{
    Skill_construct(o, 49, 6, D_003F8CB8, D_003DD3E8, D_003F8CC0);
    o->vt = D_003BA288;
    o->x368 = 0;
    o->x36C = 1;
    o->x374 = 0;
    o->x370 = 1;
    o->x360 = 0;
    o->x364 = 1;
    return o;
}
