#include "../include/function_names.h"
extern char D_003BA1F0[];
extern char D_003DD210[];
extern char D_003DD220[];
extern char D_003DD230[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillFireBlast_construct(Obj *o)
{
    Skill_construct(o, 45, 6, D_003DD210, D_003DD220, D_003DD230);
    o->vt = D_003BA1F0;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 1;
    o->x364 = 0;
    o->x370 = 0;
    return o;
}
