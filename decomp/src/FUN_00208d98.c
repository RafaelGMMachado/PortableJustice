#include "../include/function_names.h"
extern char D_003B9590[];
extern char D_003DBBD8[];
extern char D_003DBBE8[];
extern char D_003DBBF8[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillFlashBang_construct(Obj *o)
{
    Skill_construct(o, 15, 2, D_003DBBD8, D_003DBBE8, D_003DBBF8);
    o->vt = D_003B9590;
    o->x368 = 1;
    o->x36C = 0;
    o->x360 = 0;
    o->x36C = 1;
    o->x364 = 0;
    o->x370 = 0;
    return o;
}
