#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Actor Actor;

typedef struct Obj {
    void *vt;
} Obj;

extern char D_003C1608[];
extern void Breakable_construct(Obj *, Actor *, V3 *, char **);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern void GameObject_v20(Obj *, s32);

Obj *QueenBeeFloor_construct(Obj *self, Actor *actor, V3 *pos, char **env)
{
    V3 p = *pos;

    Breakable_construct(self, actor, &p, env);
    self->vt = D_003C1608;
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8800 << 26));
    GameObject_v20(self, 0);
    return self;
}
