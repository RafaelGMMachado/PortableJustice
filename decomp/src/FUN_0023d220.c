#include "../include/function_names.h"
extern char D_003BB2E0[];
extern char D_003F8FC8[];
extern char D_003DF868[];
extern char D_003DF878[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillWhirlpool_construct(Obj *o)
{
    Skill_construct(o, 61, 10, D_003F8FC8, D_003DF868, D_003DF878);
    o->vt = D_003BB2E0;
    o->x368 = 1;
    o->x36C = 0;
    o->x374 = 0;
    o->x36C = 1;
    o->x370 = 0;
    o->x360 = 0;
    o->x364 = 0;
    return o;
}
