/* FUN_0022fcf0 (SpellDome): construtor: toca a animacao e marca o evento no meio dela. Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8E38, 4");
asm(".extern D_003F8E3C, 4");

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

typedef struct SpellDome {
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
    struct Clip *anim;      /* 0x30 */
    s32 event;              /* 0x34 */
} SpellDome;

typedef SpellDome Self;

typedef struct Clip { s32 f0; s32 frames; } Clip;

extern VE D_003BAB78[];
extern char *D_003F8E38;
extern char *D_003F8E3C;
#ifdef __mips__
extern void FUN_00106a88(void *, void *, f32, s32);
#else
extern void FUN_00106a88(f32, void *, void *, s32);
#endif

extern void Spell_construct(Self *, s32, Actor *, Def *, s32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_00108660(void *, s32, f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

Self *SpellDome_construct(Self *self, s32 a1, s32 a2, s32 lvl, Actor *o, Def *def)
{
    Spell_construct(self, lvl, o, def, 1);
    self->vt = D_003BAB78;
    self->anim = 0;
    if (self->o->f3DC)
        self->anim = lump_get_entry(self->o->names[0], D_003F8E3C, 1);
    else
        self->anim = lump_get_entry(self->o->names[0], D_003F8E38, 1);
#ifdef __mips__
    FUN_00106a88(self->o->pool, self->anim, 0.2f, 0x806);
#else
    FUN_00106a88(0.2f, self->o->pool, self->anim, 0x806);
#endif
    self->event = FUN_00108660(self->anim, 3, (f32)(self->anim->frames / 2) / 60.0f);
    return self;
}
