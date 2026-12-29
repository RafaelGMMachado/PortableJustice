#include "../include/function_names.h"
extern char D_003BA320[];
extern char D_003DD578[];
extern char D_003DD588[];
extern char D_003DD5A0[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillMirrorImage_construct(Obj *o)
{
    Skill_construct(o, 52, 6, D_003DD578, D_003DD588, D_003DD5A0);
    o->vt = D_003BA320;
    return o;
}
