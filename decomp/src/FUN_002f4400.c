#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; V3 *(*fn)(void *); } VEnt;
typedef struct Obj {
    VEnt *vt;
    char pad4[0x488];
    s32 f48C;
    s32 f490;
    s32 f494;
    char pad498[0x80];
    V3 pos;
    s32 f524;
} Obj;
extern char D_003E8CE0[];
s32 FUN_002cae10(Obj *self, const char *name);

void FUN_002f4400(Obj *self) {
    VEnt *e;

    self->f48C = 0;
    self->f494 = 0;
    FUN_002cae10(self, D_003E8CE0);
    self->f524 = 0;
    e = &self->vt[1];
    self->pos = *e->fn((char *)self + e->delta);
}
