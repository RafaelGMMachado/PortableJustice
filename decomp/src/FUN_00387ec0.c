#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct O387ec0 {
    char pad0[0xC];
    void *vt;
    u8 f10;
    char pad11[3];
    s32 h14;
    V3 v18;
    s32 f24;
    s32 f28;
    V3 v2C;
} O387ec0;

extern char D_003B7F38[];
extern void PlayerState_construct_00388370(O387ec0 *, O387ec0 *);
extern void FUN_00174900(void *, void *);

O387ec0 *PlayerStateLiftObject_construct_00387ec0(O387ec0 *o, O387ec0 *s) {
    PlayerState_construct_00388370(o, s);
    o->vt = D_003B7F38;
    o->f10 = s->f10;
    FUN_00174900(&o->h14, &s->h14);
    o->v18 = s->v18;
    o->f24 = s->f24;
    o->f28 = s->f28;
    o->v2C = s->v2C;
    return o;
}
