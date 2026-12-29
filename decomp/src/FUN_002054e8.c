#include "../include/function_names.h"
asm(".extern D_003F8B28, 4");
extern char D_003B92E8[];
extern char *D_003F8B28;
extern char D_003DB988[];
extern char D_003DB998[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillBatarang_construct(Obj *o)
{
    Skill_construct(o, 14, 2, D_003F8B28, D_003DB988, D_003DB998);
    o->vt = D_003B92E8;
    o->x368 = 1;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
