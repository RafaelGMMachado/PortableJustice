#include "../include/function_names.h"
extern char D_003BB1B0[];
extern char D_003DF648[];
extern char D_003DF658[];
extern char D_003DF668[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillSwordOfAtlantis_construct(Obj *o)
{
    Skill_construct(o, 62, 10, D_003DF648, D_003DF658, D_003DF668);
    o->vt = D_003BB1B0;
    o->x368 = 1;
    o->x36C = 0;
    o->x374 = 0;
    o->x36C = 1;
    o->x370 = 0;
    o->x360 = 0;
    o->x364 = 0;
    return o;
}
