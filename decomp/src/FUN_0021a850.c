#include "../include/function_names.h"
extern char D_003B9C58[];
extern char D_003F8C48[];
extern char D_003DCAC0[];
extern char D_003DCAD8[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillThrowTiara_construct(Obj *o)
{
    Skill_construct(o, 28, 3, D_003F8C48, D_003DCAC0, D_003DCAD8);
    o->vt = D_003B9C58;
    o->x368 = 1;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
