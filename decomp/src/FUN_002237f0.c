#include "../include/function_names.h"
extern char D_003BA3B8[];
extern char D_003DD6D8[];
extern char D_003DD6E8[];
extern char D_003DD6F8[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillPolymorph_construct(Obj *o)
{
    Skill_construct(o, 48, 6, D_003DD6D8, D_003DD6E8, D_003DD6F8);
    o->vt = D_003BA3B8;
    o->x368 = 0;
    o->x36C = 1;
    o->x360 = 1;
    o->x364 = 0;
    o->x370 = 0;
    return o;
}
