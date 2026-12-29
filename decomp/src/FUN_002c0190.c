#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
/* FUN_002c0190: construtor do ator base (FUN_00188550) com componentes; arg5 (t0) vai para a base. */

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 d; s16 pad; void *f; } VE;
typedef struct { char *vt; } Obj;
typedef struct {
    char *vt;       /* 0x00 */
    f32 f4;         /* 0x04 */
    s16 h8;         /* 0x08 */
    s64 l10;        /* 0x10 */
    s32 i18;        /* 0x18 */
    s32 i1C;        /* 0x1C */
} Sub428;
typedef struct {
    void *owner;
    f32 f4;
    s32 i8, iC, i10;
    s16 h14;
    s32 i18;
} Msg;

extern char D_003C2CA0[];
extern char D_003BC860[];
extern char D_003F9A18[];
extern void GameObject_construct_00188550(void *, void *, BYREF(V3), s32);
extern void StandardBehavior_construct(void *, void *);
extern void StandardSlave_construct(void *);
extern void StandardMaster_construct_002b8218(void *);
extern void StandardExternalForce_construct_002b6ba8(void *);
extern void StandardScripting_construct(void *);
extern void ICreature_construct_003941f0(void *);
extern void StandardModel_construct_002bf378(void *);
extern void StandardEffects_construct_002bf958(void *);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern u8 StandardSlave_v4(void *);
extern void StandardSlave_v3(void *, u8);
extern void FUN_00258288(void *);
extern char *StandardBehavior_v7(void *);
extern char *StandardBehavior_v8(void *);
extern s32 FUN_00188b10(void *, char *, s32);
extern void FUN_00181df0(void *);

#define ENT(o, off) ((VE *)(((Obj *)(o))->vt + (off)))

static inline void sub428_init(Sub428 *s)
{
    ICreature_construct_003941f0(s);
    s->vt = D_003BC860;
    s->i1C = 0;
    s->h8 = 0;
    s->l10 = 0;
    s->i18 = 0;
    s->f4 = 8.0f;
}

static inline void msg_init(Msg *m, void *owner, f32 v)
{
    m->owner = owner;
    m->f4 = v;
    m->i8 = 0;
    m->iC = 0;
    m->i10 = 0;
    m->h14 = 0;
    m->i18 = 0;
}

char *ScriptActor_construct(char *self, void *p2C, BYREF_PARAM(V3, pos), s16 kind, s32 arg5)
{ BYREF_LOCAL(V3, pos)
    Msg msg;

    GameObject_construct_00188550(self, p2C, BYREF_ARG(pos), arg5);
    ((Obj *)self)->vt = D_003C2CA0;
    StandardBehavior_construct(self + 0x58, self);
    StandardSlave_construct(self + 0x334);
    StandardMaster_construct_002b8218(self + 0x348);
    StandardExternalForce_construct_002b6ba8(self + 0x3D0);
    StandardScripting_construct(self + 0x3E8);
    sub428_init((Sub428 *)(self + 0x428));
    StandardModel_construct_002bf378(self + 0x448);
    StandardEffects_construct_002bf958(self + 0x478);
    FUN_00188fd0(self, actor_get_flags(self) | ((s64)0x8000 << 16));
    StandardSlave_v3(self + 0x334, StandardSlave_v4(self + 0x334) & 0xFE);
    StandardSlave_v3(self + 0x334, StandardSlave_v4(self + 0x334) | 4);
    FUN_00258288(self);
    msg_init(&msg, self, 1.0f);
    { char *o = StandardBehavior_v7(self + 0x58); VE *e = ENT(o, 0x28); ((void (*)(void *, void *, s32))e->f)(o + e->d, self, 1); }
    { char *o = StandardBehavior_v7(self + 0x58); VE *e = ENT(o, 0x10); ((void (*)(void *, Msg *))e->f)(o + e->d, &msg); }
    { char *o = StandardBehavior_v8(self + 0x58); VE *e = ENT(o, 0x10); ((void (*)(void *, Msg *, f32))e->f)(o + e->d, &msg, 1.0f); }
    if (!FUN_00188b10(self, D_003F9A18, 0))
        FUN_00181df0(self);
    return self;
}
