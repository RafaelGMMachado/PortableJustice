#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Params {
    f32 f0;             /* 0x00 */
    f32 f4;
    f32 f8;
    f32 fC;             /* 0x0C */
} Params;

typedef struct MemberA {
    s32 a;              /* 0x00 */
    s32 b;              /* 0x04 */
    u8 c;               /* 0x08 */
    u8 d;               /* 0x09 */
} MemberA;

typedef struct MemberB {
    s32 a, b, c;
} MemberB;

typedef struct Obj {
    s32 f0;
    Params *params;     /* 0x04 */
    s32 flags;          /* 0x08 */
    s32 fC;
    void *vt;           /* 0x10 */
    s32 f14;
    MemberA m18;        /* 0x18 */
    u8 pad24[0x48 - 0x24];
    MemberB m48;        /* 0x48 */
    s32 f54;            /* 0x54 */
} Obj;

extern void ProjectileEffect_construct(Obj *, s32, s32);
extern s8 D_003BF368[];

static inline void members_ctor(MemberA *m, MemberB *n) {
    m->a = 0;
    m->b = 0;
    n->a = 0;
    n->b = 0;
    n->c = 0;
    m->c = 0;
    m->d = 0;
}

Obj *BrainiacLightningBallEffect_construct(Obj *self, s32 a1, s32 a2) {
    ProjectileEffect_construct(self, a1, a2);
    self->vt = D_003BF368;
    members_ctor(&self->m18, &self->m48);
    self->f54 = 0;
    self->params->f0 = 200.0f;
    self->flags |= 0x84;
    self->params->fC = 20.0f;
    return self;
}
