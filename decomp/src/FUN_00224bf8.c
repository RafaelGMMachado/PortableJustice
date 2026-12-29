#include "../include/function_names.h"
extern char D_003BA450[];
extern char D_003DD848[];
extern char D_003DD858[];
extern char D_003F8D20[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillProtect_construct(Obj *o)
{
    Skill_construct(o, 46, 6, D_003DD848, D_003DD858, D_003F8D20);
    o->vt = D_003BA450;
    o->x368 = 0;
    o->x36C = 1;
    o->x374 = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x370 = 1;
    return o;
}
