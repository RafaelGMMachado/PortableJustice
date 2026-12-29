#include "../include/function_names.h"
extern char D_003BAF50[];
extern char D_003DEFA0[];
extern char D_003DEFB0[];
extern char D_003DEFC0[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillFireBowShot_construct(Obj *o)
{
    Skill_construct(o, 58, 9, D_003DEFA0, D_003DEFB0, D_003DEFC0);
    o->vt = D_003BAF50;
    o->x368 = 1;
    o->x36C = 0;
    o->x374 = 0;
    o->x364 = 1;
    o->x370 = 0;
    o->x360 = 0;
    return o;
}
