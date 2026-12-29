#include "../include/function_names.h"
#include "../include/ee_abi.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef unsigned int u64 __attribute__((mode(DI)));

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Member {
    void *vt;           /* 0x00 */
    u8 b4;              /* 0x04 */
} Member;

typedef struct Obj {
    void *vt;                       /* 0x000 */
    u8 pad4[0x58 - 0x4];
    u8 m58[0x70 - 0x58];            /* 0x058 */
    u8 m70[0x238 - 0x70];           /* 0x070 */
    u8 m238[0x268 - 0x238];         /* 0x238 */
    u8 m268[0x2A8 - 0x268];         /* 0x268 */
    Member m2a8;                    /* 0x2A8 */
    u8 m2b0[4];                     /* 0x2B0 */
} Obj;

extern void GameObject_construct_00188550(Obj *, void *, BYREF(V3), s32);
extern void StandardExternalForce_construct_002b6ba8(void *);
extern void CritterBehavior_construct(void *, Obj *);
extern void StandardModel_construct_002bf378(void *);
extern void StandardScripting_construct(void *);
extern void ICreature_construct_003941f0(Member *);
extern void StandardEffects_construct_002bf958(void *);
extern void FUN_00258288(Obj *);
extern u64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, u64);
extern void FUN_00181df0(Obj *);
extern s8 D_003BC478[];
extern s8 D_003BC5E8[];

static inline void member_ctor(Member *m) {
    ICreature_construct_003941f0(m);
    m->vt = D_003BC5E8;
    m->b4 = 0;
}

Obj *CritterActor_construct(Obj *self, void *p2c, BYREF_PARAM(V3, pos), s32 i30) { BYREF_LOCAL(V3, pos)
    GameObject_construct_00188550(self, p2c, BYREF_ARG(pos), i30);
    self->vt = D_003BC478;
    StandardExternalForce_construct_002b6ba8(self->m58);
    CritterBehavior_construct(self->m70, self);
    StandardModel_construct_002bf378(self->m238);
    StandardScripting_construct(self->m268);
    member_ctor(&self->m2a8);
    StandardEffects_construct_002bf958(self->m2b0);
    FUN_00258288(self);
    FUN_00188fd0(self, actor_get_flags(self) | 0x8200);
    FUN_00181df0(self);
    return self;
}
