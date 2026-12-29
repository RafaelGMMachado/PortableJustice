#include "../include/function_names.h"
extern char D_003BB378[];
extern char D_003DF990[];
extern char D_003DF9A0[];
extern char D_003DF9B0[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillMaceThrow_construct(Obj *o)
{
    Skill_construct(o, 67, 11, D_003DF990, D_003DF9A0, D_003DF9B0);
    o->vt = D_003BB378;
    o->x368 = 1;
    o->x36C = 0;
    o->x374 = 0;
    o->x364 = 1;
    o->x370 = 0;
    o->x360 = 0;
    return o;
}
