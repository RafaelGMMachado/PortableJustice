#include "../include/function_names.h"
extern char D_003BB670[];
extern char D_003F9068[];
extern char D_003DFFD0[];
extern char D_003DFFE0[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillBullseye_construct(Obj *o)
{
    Skill_construct(o, 71, 12, D_003F9068, D_003DFFD0, D_003DFFE0);
    o->vt = D_003BB670;
    return o;
}
