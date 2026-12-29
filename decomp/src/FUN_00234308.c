/* FUN_00234308 (SpellSledgeHammer): construtor: busca o modelo e a textura da onda, toca a animacao e o som.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8E78, 4");

#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

/* componente do personagem com a vtable em +0x30 */
typedef struct Comp { char p00[0x30]; VE *vt; } Comp;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    char pool[6];           /* 0x0A8 */
    u16 fAE;                /* 0x0AE */
    char p0B0[0x1B0];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 player;             /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x450];
    Comp *f830;             /* 0x830 */
} Actor;

typedef struct Node { struct Node *next; s32 f4, f8; Actor *obj; } Node;

typedef struct Handle { Node *p; } Handle;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct S32Ref { s32 v; } S32Ref;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFV)(void *);
typedef void (*PFVF)(void *, f32);

typedef struct SpellSledgeHammer {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 f1C;                /* 0x1C */
    s32 f20;                /* 0x20 */
    char p24[8];
    VE *vt;                 /* 0x2C */
    f32 range;              /* 0x30 */
    s32 done;               /* 0x34 */
    s32 timer;              /* 0x38 */
    void *tex;              /* 0x3C */
    void *model;            /* 0x40 */
} SpellSledgeHammer;

typedef SpellSledgeHammer Self;

extern VE D_003BAD48[];
extern char D_003DE970[];
extern char D_003DE980[];
extern char D_003DEA20[];
extern char D_003DEA10[];
extern char *D_003F8E78;

extern void Spell_construct(Self *, s32, Actor *, Def *, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void *, f32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void sound(Self *self, char *name)
{
    FUN_001a43f8(lump_get_entry(self->o->names[0], name, 1), self->o, 1.0f);
}

Self *SpellSledgeHammer_construct(Self *self, s32 a1, s32 a2, s32 lvl, Actor *o, Def *def)
{
    Spell_construct(self, lvl, o, def, 1);
    self->vt = D_003BAD48;
    self->range = 60.0f;
    self->done = 0;
    self->model = lump_get_entry(self->o->names[0], D_003DE970, 1);
    self->tex = lump_get_entry(self->o->names[0], D_003DE980, 1);
    self->timer = FUN_001f4ba0(self->o, D_003DEA20, D_003DEA10, 0, 0x802, 0, 0.1f);
    sound(self, D_003F8E78);
    self->f18 = 7;
    {
        Actor *q = self->o;

        FUN_00188fd0(q, actor_get_flags(q) | 0x20000000);
    }
    return self;
}
