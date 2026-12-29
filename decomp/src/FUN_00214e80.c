#include "../include/function_names.h"
extern char D_003B99B8[];
extern char D_003F8C08[];
extern char D_003DC690[];
extern char D_003DC6A0[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillLassoYank_construct(Obj *o)
{
    Skill_construct(o, 9, 3, D_003F8C08, D_003DC690, D_003DC6A0);
    o->vt = D_003B99B8;
    return o;
}
