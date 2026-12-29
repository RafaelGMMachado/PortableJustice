#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003C5918, 4");

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 d; s16 pad; void *f; } VEntry;
typedef struct { VEntry *vtbl; f32 f4; s16 f8; s64 f10; s32 f18; s32 f1C; } Member58;
typedef struct { VEntry *vtbl; char pad4[0x2C]; } Mem;
typedef struct { void *p; } Handle;

typedef struct Obj Obj;
typedef struct { char pad[4]; VEntry *vt; } Sub;
struct Obj {
    VEntry *vtbl;                /* 0x000 */
    char pad4[4];
    f32 f8;
    char padC[0x20 - 0xC];
    char pad20[0x2C - 0x20];
    s32 f2C;
    char pad30[0x58 - 0x30];
    s8 f58;
    s8 f59;
    s8 f5A;
    char pad5B;
    Sub **f5C;
    char m60[8];
    char m68[8];
    char m70[12];
    char m7C[8];
    char m84[0x18];
    char m9C[0x1D8 - 0x9C];
    char m1D8[0x21C - 0x1D8];
    s32 f21C;
    Sub *f220[6];
    char m238[0x3F4 - 0x238];
    char m3F4[0x410 - 0x3F4];
    VEntry *f410;
    char m414[0x440 - 0x414];
    char m440[0x450 - 0x440];
    Member58 m450;
    char pad470[0x470 - 0x450 - sizeof(Member58)];
    Handle h470;
    Handle h474;
    s32 f478;
    s32 f47C;
    s32 f480;
    s32 f484;
};

typedef void (*PFV)(void *self, ...);

extern Obj * GameObject_construct_00188550(Obj *self, s32 owner, V3 *pos, s32 a3);
extern void GuardianIdleState_construct(void *);
extern void GuardianDeathState_construct(void *);
extern void GuardianMoveState_construct(void *);
extern void GuardianPivotState_construct(void *);
extern void GuardianTransitionState_construct(void *);
extern void GuardianAttackState_construct(void *);
extern void FUN_001a5ad0(void *, char *, char *);
extern void SimpleBehavior_construct(void *, Obj *);
extern void StandardExternalForce_construct_002b6ba8(void *);
extern void StandardModel_construct_002bf378(void *);
extern void StandardEffects_construct_002bf958(void *);
extern void ICreature_construct_003941f0(Member58 *m);
extern void handle_set(Handle *h, void *p);
extern void FUN_00304348(void);
extern void FUN_00181ce8(Obj *self);
extern s32 lib_strcasecmp(char *table, s32 key);
extern void FUN_002564f0(Obj *self, s32 key);
extern void FUN_00257b98(Obj *self, s32 key);
extern void FUN_002579d8(Obj *self, s32 key);
extern s64 actor_get_flags(Obj *self);
extern s32 FUN_00188fd0(Obj *self, volatile u64 flags);
extern void GameObject_v6(Obj *self, f32 v);
extern void FUN_0013bc30(Obj *self, s32 a, s32 b, s32 c);
extern VEntry D_003BC860[];
extern VEntry D_003C5918[];
extern char D_003E9AE0[];
extern char D_003E9B88[];
extern char D_003F9D40[];

static inline void member58_init(Member58 *m) {
    ICreature_construct_003941f0(m);
    m->vtbl = D_003BC860;
    m->f4 = 8.0f;
    m->f8 = 0;
    m->f10 = 0;
    m->f18 = 0;
    m->f1C = 0;
}

static inline void handle_init(Handle *h, void *p) {
    h->p = 0;
    handle_set(h, p);
}

typedef struct { s8 a, b, c; char pad; Sub **arr; } Ctl;

static inline void vinit(Sub *o, Obj *self) {
    VEntry *v = o->vt;
    ((void (*)(void *, Obj *))v[5].f)((char *)o + v[5].d, self);
}
Obj *boss_Guardian_construct(Obj *self, s32 kind, s32 owner, BYREF_PARAM(V3, pos), s32 unused, s32 env) { BYREF_LOCAL(V3, pos)
    void *p84 = self->m84;
    void *p9C = self->m9C;
    void *p410 = &self->f410;
    Member58 *p450 = &self->m450;
    Sub **p220 = self->f220;
    Ctl *c = (Ctl *)((char *)self + 0x58);
    void *p60 = self->m60;
    void *p68 = self->m68;
    void *p70 = self->m70;
    void *p7C = self->m7C;
    Sub **p;
    Sub *o;
    s32 n;
    GameObject_construct_00188550(self, owner, &pos, env);
    self->f58 = 0;
    c->b = 0;
    c->c = 0;
    c->arr = p220;
    self->vtbl = D_003C5918;
    GuardianIdleState_construct(p60);
    GuardianDeathState_construct(p68);
    GuardianMoveState_construct(p70);
    GuardianPivotState_construct(p7C);
    GuardianTransitionState_construct(p84);
    GuardianAttackState_construct(p9C);
    FUN_001a5ad0(self->m1D8, D_003E9AE0, D_003E9B88);
    self->f21C = kind;
    SimpleBehavior_construct(self->m238, self);
    StandardExternalForce_construct_002b6ba8(self->m3F4);
    StandardModel_construct_002bf378(p410);
    StandardEffects_construct_002bf958(self->m440);
    member58_init(p450);
    handle_init(&self->h470, 0);
    self->h474.p = 0;
    handle_set(&self->h474, 0);
    self->f478 = 0;
    self->f47C = 0;
    self->f480 = 0;
    self->f484 = 0;
    FUN_00304348();
    FUN_00181ce8(self);
    if (lib_strcasecmp(D_003F9D40, self->f2C) != 0) {
        FUN_002564f0(self, self->f2C);
        FUN_00257b98(self, self->f2C);
        FUN_002579d8(self, self->f2C);
    }
    {
        s32 k = self->f21C;
        s32 hi = 2;
        if (k <= hi) {
            k = (k <= -1) ? 0 : k;
        } else {
            k = 2;
        }
        self->f21C = k;
    }
    p = p220;
    n = 5;
    FUN_00188fd0(self, actor_get_flags(self) | ((u64)0x8000 << 23));
    self->f220[0] = p60;
    self->f220[1] = p68;
    self->f220[2] = p70;
    self->f220[3] = p7C;
    self->f220[4] = p84;
    self->f220[5] = p9C;
    do {
        vinit(*p++, self);
    } while (--n >= 0);
    if (kind != 0) {
        VEntry *v = self->f410;
        ((void (*)(void *, s32))v[9].f)((char *)p410 + v[9].d, 1 << (kind - 1));
    }
    {
        Sub *q = c->arr[self->f58];
        VEntry *v = q->vt;
        ((void (*)(void *))v[1].f)((char *)q + v[1].d);
    }
    GameObject_v6(self, self->f8 * 0.7f);
    FUN_0013bc30(self, 1, 1, 1);
    return self;
}
