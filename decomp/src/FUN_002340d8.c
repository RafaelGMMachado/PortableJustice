#include "../include/function_names.h"
extern char D_003BACF0[];
extern char D_003F8E70[];
extern char D_003DE870[];
extern char D_003DE888[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillPlasmaBolt_construct(Obj *o, int arg1, int arg2)
{
    Skill_construct(o, arg1, arg2, D_003F8E70, D_003DE870, D_003DE888);
    o->vt = D_003BACF0;
    return o;
}
