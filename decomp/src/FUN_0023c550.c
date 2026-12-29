#include "../include/function_names.h"
extern char D_003BB248[];
extern char D_003F8FB8[];
extern char D_003DF758[];
extern char D_003DF768[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillWaterbolt_construct(Obj *o)
{
    Skill_construct(o, 63, 10, D_003F8FB8, D_003DF758, D_003DF768);
    o->vt = D_003BB248;
    o->x368 = 1;
    o->x36C = 0;
    o->x374 = 0;
    o->x36C = 1;
    o->x370 = 0;
    o->x360 = 0;
    o->x364 = 0;
    return o;
}
