#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void (*fn)(void *, s32); } VEnt;
typedef struct Obj { s32 f0; s32 handle; VEnt *vt; } Obj;
void *handle_target(s32 *h);
s64 actor_get_flags(void *obj);

s32 EffectLightHalo_v2(Obj *self) {
    if (actor_get_flags(handle_target(&self->handle)) & 0x800000) {
        if (self != 0) {
            VEnt *e = &self->vt[21];
            e->fn((char *)self + e->delta, 3);
        }
        return 0;
    }
    return 1;
}
