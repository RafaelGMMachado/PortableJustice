#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003F7368, 4");

typedef struct { f32 x, y, z; } V3;
typedef struct { s16 d; s16 pad; void *f; } VEntry;
typedef struct { VEntry *vtbl; f32 f4; s16 f8; s64 f10; s32 f18; s32 f1C; } Member58;
typedef struct { void *p; } Handle;
typedef struct { char pad[4]; VEntry *vt; s32 f8; } Sub;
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
    char pad59[0x60 - 0x59];
    Sub m60;
    char pad6C[0xD4];
    Sub m140;
    char pad14C[4];
    s32 f150;
    s32 f154;
    s32 f158;
    char pad15C[0xFC];
    Sub m258;
    char pad264[4];
    Sub m268;
    char pad274[4];
    s32 f278;
    s32 f27C;
    s32 f280;
    char pad284[0x4E0 - 0x284];
    s32 f4E0;
    Sub *f4E4[7];
    s32 f500;
    Handle h504;
    Handle h508;
    Handle h50C;
    s32 f510;
};

extern Obj * GameObject_construct_00188550(Obj *self, void *owner, V3 *pos, s32 a3);
extern void TheKeyState_construct(void *);
extern void TheKeyStateDeath_construct(void *);
extern void *lib_memset(void *, s32, s32);
extern void TheKeyStateMakePortal_construct(void *);
extern void TheKeyStateAttack_construct(void *);
extern void SimpleBehavior_construct(void *, Obj *);
extern void StandardExternalForce_construct_002b6ba8(void *);
extern void StandardModel_construct_002bf378(void *);
extern void StandardEffects_construct_002bf958(void *);
extern void ICreature_construct_003941f0(Member58 *m);
extern void StandardTarget_construct(void *);
extern void StandardTarget_v1(void *);
extern void StandardTarget_v5(void *, s32);
extern void handle_set(Handle *h, void *p);
extern void FUN_00181ce8(Obj *self);
extern s32 lib_strcasecmp(char *table, s32 key);
extern void FUN_002564f0(Obj *self, s32 key);
extern void FUN_00257b98(Obj *self, s32 key);
extern void FUN_002579d8(Obj *self, s32 key);
extern s64 actor_get_flags(Obj *self);
extern s32 FUN_00188fd0(Obj *self, volatile u64 flags);
extern f32 world_ground_height(s32 b, V3 *out, f32 a);
extern void GameObject_v2(Obj *self, V3 *v);
extern void GameObject_v16(Obj *self, f32 v);
extern void lump_get(void *);
extern void FUN_0013bc30(Obj *self, s32 a, s32 b, s32 c);
extern void FUN_00183178(Obj *self);
extern VEntry D_003BC860[];
extern VEntry D_003C51B0[];
extern VEntry D_003C5538[];
extern VEntry D_003C55A8[];
extern VEntry D_003C58E0[];
extern VEntry D_003C5390[];
extern char D_003F9C68[];
extern char D_003E9088[];
extern char D_003E9098[];
extern char D_003E90A8[];
extern char D_003E90B8[];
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
Obj *boss_TheKey_construct(Obj *self, void *owner, BYREF_PARAM(V3, pos), s32 unused, s32 env) { BYREF_LOCAL(V3, pos)
    Member58 *p498 = (Member58 *)((char *)self + 0x498);
    void *p4B8 = (char *)self + 0x4B8;
    Sub *p60 = &self->m60;
    Sub *p140 = &self->m140;
    Sub *p258 = &self->m258;
    Sub *p268 = &self->m268;
    Ctl *c = (Ctl *)((char *)self + 0x58);
    Sub **p4E4 = self->f4E4;
    void *pAC = (char *)self + 0xAC;
    void *pB4 = (char *)self + 0xB4;
    void *p15C = (char *)self + 0x15C;
    Sub **p;
    s32 *q;
    Sub *o;
    s32 n;
    GameObject_construct_00188550(self, owner, &pos, env);
    self->f58 = 0;
    c->b = 0;
    c->c = 0;
    c->arr = p4E4;
    self->vtbl = D_003C51B0;
    TheKeyState_construct(p60);
    *(s32 *)((char *)p60 + 0x48) = 0;
    p60->vt = D_003C5538;
    lib_memset((char *)self + 0x68, 0, 0x40);
    TheKeyStateDeath_construct(pAC);
    TheKeyStateMakePortal_construct(pB4);
    TheKeyState_construct(p140);
    p140->f8 = 0;
    p140->vt = D_003C55A8;
    q = (s32 *)((char *)self + 0x150);
    self->f150 = 0;
    q[1] = 0;
    q[2] = 0;
    TheKeyStateAttack_construct(p15C);
    TheKeyState_construct(p258);
    p258->f8 = 0;
    p258->vt = D_003C58E0;
    TheKeyState_construct(p268);
    p268->f8 = 0;
    p268->vt = D_003C5390;
    self->f278 = 0;
    self->f27C = 0;
    self->f280 = 0;
    SimpleBehavior_construct((char *)self + 0x284, self);
    StandardExternalForce_construct_002b6ba8((char *)self + 0x440);
    StandardModel_construct_002bf378((char *)self + 0x458);
    StandardEffects_construct_002bf958((char *)self + 0x488);
    member58_init(p498);
    StandardTarget_construct(p4B8);
    self->f4E0 = 0;
    self->h504.p = 0;
    self->f500 = -1;
    handle_set(&self->h504, 0);
    self->h508.p = 0;
    handle_set(&self->h508, 0);
    self->h50C.p = 0;
    handle_set(&self->h50C, 0);
    FUN_00181ce8(self);
    StandardTarget_v1(p4B8);
    StandardTarget_v5(p4B8, 0);
    if (lib_strcasecmp(D_003F9C68, self->f2C) != 0) {
        FUN_002564f0(self, self->f2C);
        FUN_00257b98(self, self->f2C);
        FUN_002579d8(self, self->f2C);
    }
    p = p4E4;
    n = 6;
    self->f4E4[0] = p60;
    self->f4E4[1] = pAC;
    self->f4E4[2] = pB4;
    self->f4E4[3] = p140;
    self->f4E4[4] = p15C;
    self->f4E4[5] = p258;
    self->f4E4[6] = p268;
    do {
        vinit(*p++, self);
    } while (--n >= 0);
    {
        Sub *q = c->arr[self->f58];
        VEntry *v = q->vt;
        ((void (*)(void *))v[1].f)((char *)q + v[1].d);
    }
    pos.z = world_ground_height(D_003F7368, &pos, self->f8);
    GameObject_v2(self, &pos);
    GameObject_v16(self, 1.27f);
    FUN_00188fd0(self, actor_get_flags(self) | ((u64)0x8000 << 23));
    lump_get(D_003E9088);
    lump_get(D_003E9098);
    lump_get(D_003E90A8);
    lump_get(D_003E90B8);
    FUN_0013bc30(self, 0, 0, 1);
    FUN_00183178(self);
    self->f510 = 0;
    return self;
}
