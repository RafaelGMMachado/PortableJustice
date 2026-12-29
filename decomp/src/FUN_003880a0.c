#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;

typedef struct V3 { f32 x, y, z; } V3;

typedef struct O3880a0 {
    void *vt;
    u16 f4;
    char pad6[2];
    f32 f8;
    f32 fC;
    u8 f10;
    u8 f11;
    char pad12[2];
    f32 f14;
    V2 v18;
    s32 h20;
    s32 h24;
    s32 h28;
    s32 f2C;
    s32 f30;
    s32 f34;
    V3 v38;
    u16 f44;
    u8 f46;
    u8 f47;
    u8 f48;
    char pad49[7];
    s64 f50;
} O3880a0;

extern char D_003B6EB0[];
extern void IBody_construct_00388490(O3880a0 *, O3880a0 *);
extern void FUN_00174900(void *, void *);

O3880a0 *GameObject_construct_003880a0(O3880a0 *o, O3880a0 *s) {
    IBody_construct_00388490(o, s);
    o->vt = D_003B6EB0;
    o->f4 = s->f4;
    o->f8 = s->f8;
    o->fC = s->fC;
    o->f10 = s->f10;
    o->f11 = s->f11;
    o->f14 = s->f14;
    o->v18 = s->v18;
    FUN_00174900(&o->h20, &s->h20);
    FUN_00174900(&o->h24, &s->h24);
    FUN_00174900(&o->h28, &s->h28);
    o->f2C = s->f2C;
    o->f30 = s->f30;
    o->f34 = s->f34;
    o->v38 = s->v38;
    o->f44 = s->f44;
    o->f46 = s->f46;
    o->f47 = s->f47;
    o->f48 = s->f48;
    o->f50 = s->f50;
    return o;
}
