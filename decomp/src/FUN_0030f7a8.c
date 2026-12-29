/* FUN_0030f7a8: construtor de um ator: base, componentes, dois vetores de 8 posicoes e recursos.
 * Nomes e tipos sao hipoteses. */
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
    void *vt;           /* 0x00 */
    char pad4[4];
    f32 f8;             /* 0x08 */
    char padC[0x20];
    char *name;         /* 0x2C */
    char pad30[0x28];
    s32 f58;
    s32 f5C;
    void *h60;          /* 0x60 */
    char f64[0x30];     /* 0x64 */
    s32 f94;
    s32 f98;
    f32 f9C;            /* 0x9C */
    s32 fA0;
    f32 fA4;            /* 0xA4 */
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    char padB8[0xC0 - 0xB8];
    Obj anim;           /* 0xC0 */
    char padC4[0x27C - 0xC0 - sizeof(Obj)];
    char f27C[0x1C];    /* 0x27C */
    char f298[0x30];    /* 0x298 */
    char f2C8[0x10];    /* 0x2C8 */
    Sub sub;            /* 0x2D8 */
} Self;

extern char D_003C6AF0[];
extern char D_003BC860[];
extern char D_003F9DF8[];
extern char D_003EB150[];
extern char D_003EB1E0[];
extern char D_003EB1F0[];
extern char D_003EB200[];
extern char D_003EB210[];

extern void *GameObject_construct_00188550(void *, void *, V3 *, void *);
extern void handle_set(void *, void *);
extern void *lib_memset(void *, s32, s32);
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
extern void lump_get(char *);
extern s32 FUN_00106a88(f32, void *, void *, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern void FUN_00181ce8(void *);
extern void FUN_0013bc30(void *, s32, s32, s32);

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

static inline void v3zero(V3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

Self *boss_HOJGun_construct(Self *self, void *arg1, BYREF_PARAM(V3, pos), void *arg3)
{ BYREF_LOCAL(V3, pos)
    char *base = (char *)self;
    V3 *p;
    s32 i;
    s32 j;

    GameObject_construct_00188550(self, arg1, &pos, arg3);
    self->f58 = 0;
    self->f5C = 0;
    self->h60 = 0;
    self->vt = D_003C6AF0;
    handle_set(&self->h60, 0);
    lib_memset(self->f64, 0, 0x30);
    self->f94 = 0;
    self->f98 = 0;
    self->fA0 = 0;
    self->fAC = 0;
    self->fB0 = 0;
    self->fA8 = 1;
    self->fB4 = 1;
    SimpleBehavior_construct(&self->anim, self);
    StandardExternalForce_construct_002b6ba8(self->f27C);
    StandardModel_construct_002bf378(self->f298);
    StandardEffects_construct_002bf958(self->f2C8);
    sub_init(&self->sub);
    p = (V3 *)(base + 0x318);
    i = 7;
    do {
        v3zero(p);
        p++;
    } while (--i != -1);
    p = (V3 *)(base + 0x378);
    j = 7;
    do {
        v3zero(p);
        p++;
    } while (--j != -1);
    *(void **)(base + 0x3DC) = 0;
    *(s32 *)(base + 0x3D8) = -1;
    if (lib_strcasecmp(D_003F9DF8, self->name)) {
        FUN_002564f0(self, self->name);
        FUN_00257b98(self, self->name);
        FUN_002579d8(self, self->name);
    }
    FUN_00188fd0(self, actor_get_flags(self) & ~(s64)0x2000);
    FUN_00188fd0(self, actor_get_flags(self) | 0x200);
    {
        void *res = lump_get_entry(D_003EB150, D_003EB1E0, 1);

        FUN_00106a88(0.1f, vptr(vptr(&self->anim, 8), 11), res, 3);
    }
    self->f94 = 0;
    self->f98 = 0;
    FUN_00181ce8(self);
    *(s32 *)(base + 0x2F8) = 0;
    *(s32 *)(base + 0x2FC) = 0;
    *(s32 *)(base + 0x300) = 0;
    *(s32 *)(base + 0x304) = 0;
    *(s32 *)(base + 0x308) = 0;
    *(s32 *)(base + 0x30C) = 0;
    *(s32 *)(base + 0x310) = 0;
    *(s32 *)(base + 0x314) = 0;
    self->f9C = self->f8;
    self->fA4 = 90.0f;
    FUN_0013bc30(self, 1, 0, 1);
    lump_get(D_003EB1F0);
    *(void **)(base + 0x3DC) = lump_get_entry(D_003EB200, D_003EB210, 1);
    return self;
}
