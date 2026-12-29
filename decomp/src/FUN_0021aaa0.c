/* FUN_0021aaa0: construtor da SkillMindBomb (base FUN_0019e3d8). Nomes sao hipoteses. */
#include "../include/function_names.h"
extern char D_003B9CF0[];
extern char D_003F8C58[];
extern char D_003DCBC0[];
typedef struct { char pad[0x360]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj;
extern void Skill_construct(Obj *, int, int, char *, char *, char *);

Obj *SkillMindBomb_construct(Obj *o)
{
    Skill_construct(o, 40, 1, D_003F8C58, 0, D_003DCBC0);
    o->vt = D_003B9CF0;
    o->x368 = 1;
    o->x36C = 1;
    o->x360 = 0;
    o->x364 = 1;
    o->x370 = 0;
    return o;
}
