#include "../include/function_names.h"
extern char D_003BBA00[];
extern char D_003E06F0[];
extern char D_003F90E0[];
extern char D_003E0700[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillBCFlyingCharge_construct(Obj *o)
{
    Skill_construct(o, 72, 14, D_003E06F0, D_003F90E0, D_003E0700);
    o->vt = D_003BBA00;
    o->x368 = 1;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
