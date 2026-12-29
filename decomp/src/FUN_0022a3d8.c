#include "../include/function_names.h"
extern char D_003BA878[];
extern char D_003F8DA0[];
extern char D_003DE080[];
extern char D_003DE090[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillWhirlwind_construct(Obj *o)
{
    Skill_construct(o, 47, 4, D_003F8DA0, D_003DE080, D_003DE090);
    o->vt = D_003BA878;
    o->x368 = 1;
    o->x36C = 0;
    o->x360 = 1;
    o->x364 = 0;
    o->x370 = 0;
    return o;
}
