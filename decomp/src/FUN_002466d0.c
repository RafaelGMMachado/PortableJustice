#include "../include/function_names.h"
extern char D_003BB8D0[];
extern char D_003F90C0[];
extern char D_003E0470[];
extern char D_003E0488[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillBCPowerKick_construct(Obj *o)
{
    Skill_construct(o, 74, 14, D_003F90C0, D_003E0470, D_003E0488);
    o->vt = D_003BB8D0;
    o->x368 = 1;
    o->x36C = 1;
    o->x360 = 1;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
