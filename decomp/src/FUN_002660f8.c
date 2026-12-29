#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x, y, z; } V3;
typedef struct { u8 pad00[0x48]; s16 delta; s16 pad4A; V3 *(*getPos)(void *); } Vt;
typedef struct { Vt *vt; } Obj;
typedef struct { void *vt; V3 pos; } Shape;

void CritterSteering_v4(Shape *self, void *unused, Obj *obj)
{
    Vt *vt = obj->vt;

    self->pos = *vt->getPos((char *)obj + vt->delta);
}
