#include "../include/function_names.h"
extern char D_003BAB20[];
extern char D_003DE418[];
extern char D_003DE428[];
extern char D_003DE440[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillCreateCreature_construct(Obj *o, int arg1, int arg2)
{
    Skill_construct(o, arg1, arg2, D_003DE418, D_003DE428, D_003DE440);
    o->vt = D_003BAB20;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x370 = 1;
    return o;
}
