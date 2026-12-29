#include "../include/function_names.h"
extern char D_003BA4E8[];
extern char D_003F8D28[];
extern char D_003DD958[];
extern char D_003DD968[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillTimestop_construct(Obj *o)
{
    Skill_construct(o, 51, 6, D_003F8D28, D_003DD958, D_003DD968);
    o->vt = D_003BA4E8;
    o->x368 = 1;
    o->x36C = 0;
    o->x360 = 1;
    o->x364 = 0;
    o->x370 = 0;
    return o;
}
