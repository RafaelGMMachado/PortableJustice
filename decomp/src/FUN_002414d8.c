#include "../include/function_names.h"
extern char D_003BB5D8[];
extern char D_003F9048[];
extern char D_003DFE60[];
extern char D_003DFE70[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillBirdOfPrey_construct(Obj *o)
{
    Skill_construct(o, 70, 12, D_003F9048, D_003DFE60, D_003DFE70);
    o->vt = D_003BB5D8;
    return o;
}
