#include "../include/function_names.h"
extern char D_003BABB8[];
extern char D_003F8E28[];
extern char D_003DE500[];
extern char D_003F8E30[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillDome_construct(Obj *o, int arg1, int arg2)
{
    Skill_construct(o, arg1, arg2, D_003F8E28, D_003DE500, D_003F8E30);
    o->vt = D_003BABB8;
    o->x368 = 0;
    o->x36C = 1;
    o->x360 = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x370 = 1;
    return o;
}
