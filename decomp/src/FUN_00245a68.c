#include "../include/function_names.h"
extern char D_003BB838[];
extern char D_003E0388[];
extern char D_003E0398[];
extern char D_003F90B0[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillBCMartial_construct(Obj *o)
{
    Skill_construct(o, 73, 14, D_003E0388, D_003E0398, D_003F90B0);
    o->vt = D_003BB838;
    o->x368 = 0;
    o->x368 = 0;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x370 = 0;
    return o;
}
