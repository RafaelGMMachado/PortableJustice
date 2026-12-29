#include "../include/function_names.h"
extern char D_003B9D88[];
extern char D_003DCD50[];
extern char D_003DCD60[];
extern char D_003DCD70[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillMindControl_construct(Obj *o)
{
    Skill_construct(o, 16, 1, D_003DCD50, D_003DCD60, D_003DCD70);
    o->vt = D_003B9D88;
    o->x368 = 1;
    o->x36C = 0;
    o->x360 = 0;
    o->x36C = 1;
    o->x364 = 0;
    o->x370 = 0;
    return o;
}
