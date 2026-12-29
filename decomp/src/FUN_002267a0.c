#include "../include/function_names.h"
extern char D_003BA580[];
extern char D_003DDA48[];
extern char D_003DDA58[];
extern char D_003F8D40[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillFlurryoffists_construct(Obj *o)
{
    Skill_construct(o, 53, 4, D_003DDA48, D_003DDA58, D_003F8D40);
    o->vt = D_003BA580;
    o->x368 = 1;
    o->x368 = 0;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x370 = 0;
    return o;
}
