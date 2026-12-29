#include "../include/function_names.h"
extern char D_003B91B8[];
extern char D_003DB678[];
extern char D_003DB688[];
extern char D_003DB698[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillStanceOfSteel_construct(Obj *o)
{
    Skill_construct(o, 11, 0, D_003DB678, D_003DB688, D_003DB698);
    o->vt = D_003B91B8;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x370 = 1;
    return o;
}
