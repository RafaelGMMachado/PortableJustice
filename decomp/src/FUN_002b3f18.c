/* Construtor de um ator: base, componentes, recurso e flags. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct VEnt {
    s16 d;
    s16 pad;
    void (*fn)();
} VEnt;

typedef struct Obj {
    VEnt *vt;
} Obj;

typedef struct Sub {
    void *vt;
    f32 scale;          /* 0x04 */
    s16 f8;
    char padA[6];
    s64 f10;
    s32 f18;
    s32 f1C;
} Sub;

typedef struct Self {
    void *vt;
    char pad4[0x28];
    char *name;         /* 0x2C */
    char pad30[0x28];
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    char f74[0x30];     /* 0x74 */
    Obj anim;           /* 0xA4 */
    char padA8[0x260 - 0xA8];
    char f260[0x18];    /* 0x260 */
    char f278[0x30];    /* 0x278 */
    char f2A8[0x10];    /* 0x2A8 */
    Sub sub;            /* 0x2B8 */
} Self;

extern char D_003C0638[];
extern char D_003BC860[];
extern char D_003F9928[];
extern char D_003E5590[];
extern char D_003E5B58[];

extern void * GameObject_construct_00188550(void *, void *, V3 *, void *);
extern void * lib_memset(void *, s32, s32);
extern void SimpleBehavior_construct(void *, void *);
extern void StandardExternalForce_construct_002b6ba8(void *);
extern void StandardModel_construct_002bf378(void *);
extern void StandardEffects_construct_002bf958(void *);
extern void ICreature_construct_003941f0(void *);
extern s32 lib_strcasecmp(char *, char *);
extern void FUN_002564f0(void *, char *);
extern void FUN_00257b98(void *, char *);
extern void FUN_002579d8(void *, char *);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_00106a88(f32, void *, void *, s32);
extern void StandardModel_v9(void *, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00181ce8(void *);

static inline void *vptr(void *o, s32 slot)
{
    VEnt *e = &((Obj *)o)->vt[slot];

    return ((void *(*)(void *))e->fn)((char *)o + e->d);
}

static inline void sub_init(Sub *s)
{
    ICreature_construct_003941f0(s);
    s->vt = D_003BC860;
    s->scale = 8.0f;
    s->f8 = 0;
    s->f10 = 0;
    s->f18 = 0;
    s->f1C = 0;
}

Self *HOJGlobe_construct(Self *self, void *arg1, BYREF_PARAM(V3, pos), void *arg3)
{ BYREF_LOCAL(V3, pos)
    void *res;

    GameObject_construct_00188550(self, arg1, &pos, arg3);
    self->vt = D_003C0638;
    self->f58 = 0;
    self->f5C = 0;
    self->f60 = 1;
    self->f6C = 0;
    self->f70 = 0;
    self->f68 = 1;
    lib_memset(self->f74, 0, 0x30);
    SimpleBehavior_construct(&self->anim, self);
    StandardExternalForce_construct_002b6ba8(self->f260);
    StandardModel_construct_002bf378(self->f278);
    StandardEffects_construct_002bf958(self->f2A8);
    sub_init(&self->sub);
    if (lib_strcasecmp(D_003F9928, self->name)) {
        FUN_002564f0(self, self->name);
        FUN_00257b98(self, self->name);
        FUN_002579d8(self, self->name);
    }
    res = lump_get_entry(D_003E5590, D_003E5B58, 1);
    FUN_00106a88(0.1f, vptr(vptr(&self->anim, 8), 11), res, 3);
    StandardModel_v9(self->f278, 1);
    FUN_00188fd0(self, actor_get_flags(self) | 0x20001200);
    self->f6C = 0;
    self->f58 = 0;
    FUN_00181ce8(self);
    return self;
}
