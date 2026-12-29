#include "../include/function_names.h"
extern char D_003BAE20[];
extern char D_003F8EB8[];
extern char D_003DEB88[];
extern char D_003F8EC0[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillBowShot_construct(Obj *o)
{
    Skill_construct(o, 55, 9, D_003F8EB8, D_003DEB88, D_003F8EC0);
    o->vt = D_003BAE20;
    o->x368 = 1;
    o->x36C = 0;
    o->x374 = 0;
    o->x364 = 1;
    o->x370 = 0;
    o->x360 = 0;
    return o;
}
