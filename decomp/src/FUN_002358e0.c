#include "../include/function_names.h"
extern char D_003BAEB8[];
extern char D_003DED70[];
extern char D_003DED80[];
extern char D_003DED90[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillExplodingBowShot_construct(Obj *o)
{
    Skill_construct(o, 56, 9, D_003DED70, D_003DED80, D_003DED90);
    o->vt = D_003BAEB8;
    o->x368 = 1;
    o->x36C = 0;
    o->x374 = 0;
    o->x364 = 1;
    o->x370 = 0;
    o->x360 = 0;
    return o;
}
