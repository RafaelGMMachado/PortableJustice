#include "../include/function_names.h"
typedef signed int s32; typedef float f32;
typedef int s64 __attribute__((mode(DI)));

typedef struct { f32 x, y, z; } V3;
typedef struct Obj {
    char pad0[0x1B0];
    V3 v;
    char pad1BC[4];
} Obj;

void StandardEffects_v9(char *, V3 *);
s64 actor_get_flags(Obj *);
void FUN_00188fd0(Obj *, s64);

void BehaviorlessTileActor_v30(Obj *self, V3 *d)
{
    V3 *p;

    StandardEffects_v9((char *)self + 0x1BC, d);
    p = &self->v;
    if (p->z > 0.0f) {
        p->z -= d->z;
        if (d->z > 0.0f && p->z > 0.0f) {
            FUN_00188fd0(self, actor_get_flags(self) | 0x400000);
        } else if (p->z <= 0.0f) {
            FUN_00188fd0(self, actor_get_flags(self) | 0x02800200);
        }
    }
}
