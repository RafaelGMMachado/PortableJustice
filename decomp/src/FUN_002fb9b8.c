/* FUN_002fb9b8: construtor de classe derivada (base FUN_00188550), irmao de FUN_002fe2b8. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct {
    f32 x, y, z;
} V3;

typedef struct {
    s16 d;
    s16 pad;
    void *f;
} VEntry;

typedef struct {
    VEntry *vtbl;           /* 0x00 */
    f32 f4;
    s16 f8;
    s64 f10;
    s32 f18;
    s32 f1C;
} Member58;

typedef struct {
    VEntry *vtbl;
    char pad4[0x2C];
} Member78;

typedef struct {
    s32 a[5];
} MemberA8;

typedef struct {
    VEntry *vtbl;
} MemberC4;

typedef struct {
    u32 a : 2;
    u32 b : 16;
    u32 c : 1;
    u32 d : 5;
    u32 e : 5;
} Bits;

typedef struct {
    char pad0[0x18];
    Bits f;
} Member278;

typedef struct {
    VEntry *vtbl;           /* 0x000 */
    char pad4[0x28];
    char *f2C;              /* 0x02C */
    char pad30[0x58 - 0x30];
    Member58 m58;           /* 0x058 */
    Member78 m78;           /* 0x078 */
    MemberA8 mA8;           /* 0x0A8 */
    char hBC[8];            /* 0x0BC */
    MemberC4 mC4;           /* 0x0C4 */
    char padC8[0x278 - 0xC8];
    Member278 m278;         /* 0x278 */
} Obj;

typedef s32 (*PFGet)(void *self);
typedef void (*PFSet)(void *self, u8 v);
typedef void *(*PFPtr)(void *self);

extern void GameObject_construct_00188550(Obj *self, void *owner, V3 *pos, s32 a3);
extern void ICreature_construct_003941f0(Member58 *m);
extern void StandardModel_construct_002bf378(Member78 *m);
extern void StandardSlave_construct(MemberA8 *m);
extern void SimpleBehavior_construct(void *h, Obj *self);
extern void StandardExternalForce_construct_002b6ba8(void *m);
extern void FUN_00181ce8(Obj *self);
extern void GameObject_v6(Obj *self, f32 v);
extern s32 lib_strcasecmp(char *table, char *key);
extern void FUN_002564f0(Obj *self, char *key);
extern void FUN_00257b98(Obj *self, char *key);
extern void FUN_002579d8(Obj *self, char *key);
extern void StandardSlave_v1(MemberA8 *m, Obj *self);
extern s64 actor_get_flags(Obj *self);
extern void FUN_00188fd0(Obj *self, s64 flags);
extern void GameObject_v16(Obj *self, f32 v);
extern void *lump_get_entry(char *a, char *b, s32 c);
extern s32 FUN_00106a88(f32 v, void *a, void *res, s32 c);
extern VEntry D_003C53C8[];
extern VEntry D_003BC860[];
extern char D_003F9C98[];
extern char D_003E9338[];
extern char D_003E9348[];

static inline void *memberC4_get(MemberC4 *o) {
    return ((PFPtr)o->vtbl[11].f)((char *)o + o->vtbl[11].d);
}

static inline void member278_init(Member278 *m) {
    StandardExternalForce_construct_002b6ba8(m);
    m->f.a = 0;
    m->f.b = 0;
    m->f.c = 0;
    m->f.d = 0x1E;
    m->f.e = 0x1E;
}

static inline void bits(Member278 *m) { Bits *b = &m->f;
    b->a = 0;
    b->b = 0;
    b->c = 0;
    b->d = 0x1E;
    b->e = 0x1E;
}

static inline void member58_init(Member58 *m) {
    ICreature_construct_003941f0(m);
    m->vtbl = D_003BC860;
    m->f4 = 8.0f;
    m->f8 = 0;
    m->f10 = 0;
    m->f18 = 0;
    m->f1C = 0;
}

Obj *boss_TheKeyGrenade_construct(Obj *self, void *owner, BYREF_PARAM(V3, pos), s32 unused, s32 kind) { BYREF_LOCAL(V3, pos)
    Member78 *m = &self->m78;
    MemberA8 *a8 = &self->mA8;
    void *snd;

    GameObject_construct_00188550(self, owner, &pos, kind);
    self->vtbl = D_003C53C8;
    member58_init(&self->m58);
    StandardModel_construct_002bf378(m);
    StandardSlave_construct(a8);
    SimpleBehavior_construct(self->hBC, self);
    StandardExternalForce_construct_002b6ba8(&self->m278);
    bits(&self->m278);
    FUN_00181ce8(self);
    GameObject_v6(self, 12.0f);
    if (lib_strcasecmp(D_003F9C98, self->f2C) != 0) {
        FUN_002564f0(self, self->f2C);
        FUN_00257b98(self, self->f2C);
        FUN_002579d8(self, self->f2C);
    }
    StandardSlave_v1(a8, self);
    FUN_00188fd0(self, actor_get_flags(self) | (((u64)0x8400 << 21) | 0x1000));
    {
        VEntry *set = &m->vtbl[15];
        char *that = (char *)m + set->d;
        VEntry *get = &m->vtbl[14];

        ((PFSet)set->f)(that, ((PFGet)get->f)((char *)m + get->d) | 1);
    }
    GameObject_v16(self, 0.2f);
    snd = lump_get_entry(D_003E9338, D_003E9348, 1);
    FUN_00106a88(0.0f, memberC4_get(&self->mC4), snd, 0x806);
    return self;
}
