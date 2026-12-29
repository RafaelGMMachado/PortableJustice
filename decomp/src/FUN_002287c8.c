#include "../include/function_names.h"
extern char D_003BA6B0[];
extern char D_003DDCF8[];
extern char D_003DDD08[];
extern char D_003DDD20[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillSpeedBoost_construct(Obj *o)
{
    Skill_construct(o, 44, 4, D_003DDCF8, D_003DDD08, D_003DDD20);
    o->vt = D_003BA6B0;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 0;
    o->x364 = 0;
    o->x370 = 1;
    return o;
}
