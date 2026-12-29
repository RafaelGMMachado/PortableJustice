#include "../include/function_names.h"
extern char D_003BA7E0[];
extern char D_003DDF90[];
extern char D_003DDFA0[];
extern char D_003DDFB8[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillSupersonicEvade_construct(Obj *o)
{
    Skill_construct(o, 42, 4, D_003DDF90, D_003DDFA0, D_003DDFB8);
    o->vt = D_003BA7E0;
    o->x368 = 0;
    o->x36C = 0;
    o->x360 = 1;
    o->x374 = 1;
    o->x364 = 0;
    o->x370 = 0;
    return o;
}
