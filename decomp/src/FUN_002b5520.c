#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Obj { char pad0[0x58]; char list[4]; } Obj;
typedef struct Hit {
    Obj *owner;
    f32 amount;
    V3 pos;
    u16 flags;
    s32 extra;
} Hit;
s32 FUN_00181f50(Obj *self, s32 n);
s32 StandardEffects_v8(void *list, Hit *hit);

void SecretObjectShhhhh_v23(Obj *self) {
    if (FUN_00181f50(self, 600)) {
        Hit hit;
        V3 *pos = &hit.pos;

        hit.owner = self;
        hit.amount = 1.0f;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
        hit.flags = 0;
        hit.extra = 0;
        StandardEffects_v8(self->list, &hit);
    }
}
