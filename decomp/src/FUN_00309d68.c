/* FUN_00309d68: construtor de um objeto de jogo com 7 componentes; nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003F7368, 4");

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 d; s16 pad; void *f; } VEntry;
typedef struct { VEntry *vtbl; f32 f4; s16 f8; s64 f10; s32 f18; s32 f1C; } Member58;
typedef struct { void *p; } Handle;
typedef struct { s32 f0; VEntry *vt; s32 f8; } Sub;
typedef struct { s8 a, b, c; char pad; Sub **arr; } Ctl;

typedef struct Obj Obj;
struct Obj {
    VEntry *vtbl;                /* 0x000 */
    char pad4[4];
    f32 f8;
    char padC[0x2C - 0xC];
    s32 f2C;
    char pad30[0x58 - 0x30];
    s8 f58;
    char pad59[0x5C - 0x59];
    Sub **f5C;
    char pad60[0xD0 - 0x60];
    Handle hD0;                  /* 0x0D0 */
    char padD4[0x2C0 - 0xD4];
    Sub *list[7];                /* 0x2C0 */
    s32 f2DC;
    char pad2E0[0x304 - 0x2E0];
    s32 f304;
    char pad308[0x314 - 0x308];
    s32 f314;
    char pad318[0x3FC - 0x318];
    s32 f3FC;
    s32 f400;
};

extern Obj *GameObject_construct_00188550(Obj *self, void *owner, V3 *pos, s32 a3);
extern void StandardExternalForce_construct_002b6ba8(void *);
extern void StandardTarget_construct(void *);
extern void StandardModel_construct_002bf378(void *);
extern void handle_set(Handle *h, void *p);
extern void ICreature_construct_003941f0(Member58 *m);
extern void StandardEffects_construct_002bf958(void *);
extern void SimpleBehavior_construct(void *, Obj *);
extern void WMLeaderStateIdle_construct(void *);
extern void WMLeaderStateDeath_construct(void *);
extern void WMLeaderState_construct(void *);
extern void WMLeaderStateAttack_construct(void *);
extern void WMLeaderStateShocked_construct(void *);
extern void WMLeaderStateHeal_construct(void *);
extern void WMLeaderStateRetreat_construct(void *);
extern void FUN_00181ce8(Obj *self);
extern void StandardTarget_v1(void *);
extern void StandardTarget_v5(void *, s32);
extern s32 lib_strcasecmp(char *table, s32 key);
extern void FUN_002564f0(Obj *self, s32 key);
extern void FUN_00257b98(Obj *self, s32 key);
extern void FUN_002579d8(Obj *self, s32 key);
extern f32 world_ground_height(s32 b, V3 *out, f32 a);
extern void GameObject_v2(Obj *self, V3 *v);
extern s64 actor_get_flags(Obj *self);
extern s32 FUN_00188fd0(Obj *self, volatile u64 flags);
extern void GameObject_v6(Obj *self, f32 v);
extern void FUN_0013bc30(Obj *self, s32 a, s32 b, s32 c);
extern void FUN_00183178(Obj *self);
extern VEntry D_003BC860[];
extern VEntry D_003C5E78[];
extern VEntry D_003C68D8[];
extern char D_003F9D70[];
extern s32 D_003F7368;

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

static inline void vinit(Sub *o, Obj *self) {
    VEntry *v = o->vt;
    ((void (*)(void *, Obj *))v[5].f)((char *)o + v[5].d, self);
}

Obj *boss_WMLeader_construct(Obj *self, void *owner, BYREF_PARAM(V3, pos), s32 unused, s32 env) { BYREF_LOCAL(V3, pos)
    Member58 *pD8 = (Member58 *)((char *)self + 0xD8);
    void *p78 = (char *)self + 0x78;
    Sub *p2F0 = (Sub *)((char *)self + 0x2F0);
    Ctl *c = (Ctl *)((char *)self + 0x58);
    Sub *p2E0 = (Sub *)((char *)self + 0x2E0);
    Sub *p2E8 = (Sub *)((char *)self + 0x2E8);
    Sub *p320 = (Sub *)((char *)self + 0x320);
    Sub *p3DC = (Sub *)((char *)self + 0x3DC);
    Sub *p3E8 = (Sub *)((char *)self + 0x3E8);
    Sub *p3F0 = (Sub *)((char *)self + 0x3F0);
    s32 *q;
    s32 *r;
    s32 i;

    GameObject_construct_00188550(self, owner, &pos, env);
    self->f58 = 0;
    c->arr = self->list;
    c->b = 0;
    c->c = 0;
    self->vtbl = D_003C5E78;
    StandardExternalForce_construct_002b6ba8((char *)self + 0x60);
    StandardTarget_construct(p78);
    StandardModel_construct_002bf378((char *)self + 0xA0);
    handle_init(&self->hD0, 0);
    member58_init(pD8);
    StandardEffects_construct_002bf958((char *)self + 0xF8);
    SimpleBehavior_construct((char *)self + 0x104, self);
    self->f2DC = -1;
    WMLeaderStateIdle_construct(p2E0);
    WMLeaderStateDeath_construct(p2E8);
    WMLeaderState_construct(p2F0);
    p2F0->f8 = 0;
    p2F0->vt = D_003C68D8;
    q = &self->f304;
    self->f304 = 0;
    q[1] = 0;
    q[2] = 0;
    r = &self->f314;
    self->f314 = 0;
    r[1] = 0;
    r[2] = 0;
    WMLeaderStateAttack_construct(p320);
    WMLeaderStateShocked_construct(p3DC);
    WMLeaderStateHeal_construct(p3E8);
    WMLeaderStateRetreat_construct(p3F0);
    self->f3FC = 0;
    self->f400 = 1;
    FUN_00181ce8(self);
    StandardTarget_v1(p78);
    StandardTarget_v5(p78, 0);
    if (lib_strcasecmp(D_003F9D70, self->f2C) != 0) {
        FUN_002564f0(self, self->f2C);
        FUN_00257b98(self, self->f2C);
        FUN_002579d8(self, self->f2C);
    }
    self->list[0] = p2E0;
    self->list[1] = p2E8;
    self->list[2] = p2F0;
    self->list[3] = p320;
    self->list[4] = p3DC;
    self->list[5] = p3E8;
    self->list[6] = p3F0;
    for (i = 0; i < 7; i++)
        vinit(self->f5C[i], self);
    pos.z = world_ground_height(D_003F7368, &pos, self->f8);
    GameObject_v2(self, &pos);
    FUN_00188fd0(self, actor_get_flags(self) | ((u64)0x8000 << 23));
    {
        Sub *s = c->arr[self->f58];
        VEntry *v = s->vt;
        ((void (*)(void *))v[1].f)((char *)s + v[1].d);
    }
    FUN_0013bc30(self, 1, 1, 1);
    GameObject_v6(self, self->f8 + self->f8);
    FUN_00183178(self);
    return self;
}
