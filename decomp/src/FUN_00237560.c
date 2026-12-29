#include "../include/function_names.h"
extern char D_003BAFE8[];
extern char D_003DF140[];
extern char D_003DF150[];
extern char D_003DF160[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillRainingArrows_construct(Obj *o)
{
    Skill_construct(o, 57, 9, D_003DF140, D_003DF150, D_003DF160);
    o->vt = D_003BAFE8;
    o->x368 = 1;
    o->x36C = 0;
    o->x374 = 0;
    o->x364 = 1;
    o->x370 = 0;
    o->x360 = 0;
    return o;
}
