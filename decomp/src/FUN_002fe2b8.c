/* FUN_002fe2b8: construtor de classe derivada (base FUN_00188550). */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

asm(".extern D_003F9CDC, 4");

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
    void *p;
} Handle;

typedef struct {
    s32 a;                  /* 0x00 */
    s32 b;                  /* 0x04 */
    u8 c;                   /* 0x08 */
    u8 d;                   /* 0x09 */
} FieldA8;

typedef struct {
    void *vtbl;             /* 0x000 */
    char pad4[0x28];
    s32 f2C;                /* 0x02C */
    char pad30[0x58 - 0x30];
    Member58 m58;           /* 0x058 */
    Member78 m78;           /* 0x078 */
    FieldA8 fA8;            /* 0x0A8 */
    char padB4[0xD8 - 0xB4];
    V3 vD8;                 /* 0x0D8 */
    s32 fE4;
    s32 fE8;
    s32 fEC;
    s32 fF0;
    s32 fF4;
    Handle hF8;             /* 0x0F8 */
    s32 fFC;
    s32 f100;
    s32 f104;
    s32 f108;
    s32 f10C;
} Obj;

typedef s32 (*PFGet)(void *self);
typedef void (*PFSet)(void *self, u8 v);

extern void GameObject_construct_00188550(Obj *self, void *owner, V3 *pos, s32 a3);
extern void ICreature_construct_003941f0(Member58 *m);
extern void StandardModel_construct_002bf378(Member78 *m);
extern void handle_set(Handle *h, void *p);
extern void FUN_00181ce8(Obj *self);
extern s32 lib_strcasecmp(char *table, s32 key);
extern void FUN_002564f0(Obj *self, s32 key);
extern void FUN_00257b98(Obj *self, s32 key);
extern void FUN_002579d8(Obj *self, s32 key);
extern s64 actor_get_flags(Obj *self);
extern s32 FUN_00188fd0(Obj *self, volatile u64 flags);
extern void *lump_get_entry(char *a, char *b, s32 c);
extern s32 FUN_001a43f8(void *res, Obj *self, f32 t);
extern VEntry D_003C55E0[];
extern VEntry D_003BC860[];
extern char D_003F9CE0[];
extern char D_003E96E8[];
extern char *D_003F9CDC;

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

/* O vetor em 0xD8 e inicializado no meio do campo em 0xA8: essa ordem e a do original. */
static inline void fieldA8_init(FieldA8 *f, V3 *v) {
    f->a = 0;
    f->b = 0;
    v3_set(v, 0.0f, 0.0f, 0.0f);
    f->c = 0;
    f->d = 0;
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


static inline void handle_init(Handle *h, void *p) {
    h->p = 0;
    handle_set(h, p);
}

Obj *boss_TheKeyPortal_construct(Obj *self, void *owner, BYREF_PARAM(V3, pos), s32 unused, s32 kind) { BYREF_LOCAL(V3, pos)
    Member78 *m = &self->m78;

    GameObject_construct_00188550(self, owner, &pos, kind);
    self->vtbl = D_003C55E0;
    member58_init(&self->m58);
    StandardModel_construct_002bf378(m);
    fieldA8_init(&self->fA8, &self->vD8);
    self->fE4 = 0;
    self->fE8 = 0;
    self->fEC = -1;
    self->fF0 = -1;
    self->fF4 = 0;
    handle_init(&self->hF8, 0);
    self->fFC = 0;
    self->f100 = 0;
    self->f104 = 1;
    self->f108 = -1;
    self->f10C = 0;
    FUN_00181ce8(self);
    if (lib_strcasecmp(D_003F9CE0, self->f2C) != 0) {
        FUN_002564f0(self, self->f2C);
        FUN_00257b98(self, self->f2C);
        FUN_002579d8(self, self->f2C);
    }
    FUN_00188fd0(self, actor_get_flags(self) | (((u64)0x8000 << 21) | 0x3200));
    {
        VEntry *set = &m->vtbl[15];
        char *that = (char *)m + set->d;
        VEntry *get = &m->vtbl[14];

        ((PFSet)set->f)(that, ((PFGet)get->f)((char *)m + get->d) | 1);
    }
    FUN_001a43f8(lump_get_entry(D_003E96E8, D_003F9CDC, 1), self, 1.0f);
    return self;
}
