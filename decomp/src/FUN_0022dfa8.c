/* FUN_0022dfa8 (SpellCage): construtor: toca a animacao, escolhe o alvo e toca o som. Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8DD8, 4");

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

/* maquina de estados (FUN_001f5e48) */
typedef struct State {
    u8 cur;                 /* 0x00 */
    char p01[7];
    s32 start;              /* 0x08 */
    s32 len;                /* 0x0C */
    char *name;             /* 0x10 */
    char *vt;               /* 0x14 */
} State;

typedef struct SpellCage {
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
    Handle target;          /* 0x30 */
    V3 pos;                 /* 0x34 */
    State st;               /* 0x40 */
    s32 end;                /* 0x58 */
    s32 f5C;                /* 0x5C */
    s8 f60;                 /* 0x60 */
    Handle wall[5];         /* 0x64 */
} SpellCage;

typedef SpellCage Self;

extern VE D_003BAA48[];
extern char D_003DE368[];
extern char D_003DE380[];
extern char D_003F8DE8[];
extern char D_003F8DF0[];
extern char *D_003F8DD8;
extern void Power_StateManager_construct(State *);
extern s32 FUN_001f5ef0(State *, s32, char *, s32);
extern void FUN_0022eff0(Self *);

extern S32Ref D_003F736C;
extern void Spell_construct(Self *, s32, Actor *, Def *, s32);
extern void handle_set(Handle *, void *);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void *, f32);
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline void sound(Self *self, char *name)
{
    FUN_001a43f8(lump_get_entry(self->o->names[0], name, 1), self->o, 1.0f);
}

static inline void h_init(Handle *h) { h->p = 0; handle_set(h, 0); }

Self *SpellCage_construct(Self *self, s32 a1, s32 a2, s32 lvl, Actor *o, Def *def)
{
    s32 k;

    Spell_construct(self, lvl, o, def, 1);
    self->vt = D_003BAA48;
    h_init(&self->target);
    v3_zero(&self->pos);
    Power_StateManager_construct(&self->st);
    self->end = 0;
    self->f5C = 0;
    self->f60 = 0;
    {
        Handle *h = self->wall;
        s32 n = 4;

        do {
            h_init(h);
            h++;
            n--;
        } while (n != -1);
    }
    k = FUN_001f4ba0(self->o, D_003DE368, D_003DE380, 1, 0x806, 0, 0.2f);
    if (k < 0) {
        self->end = D_003F736C.v;
        FUN_001f5ef0(&self->st, 3, D_003F8DE8, 99999);
    } else {
        FUN_001f5ef0(&self->st, 0, D_003F8DF0, k);
        FUN_0022eff0(self);
        sound(self, D_003F8DD8);
    }
    return self;
}
