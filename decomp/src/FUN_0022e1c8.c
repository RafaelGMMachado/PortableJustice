/* FUN_0022e1c8 (SpellCage): estado 0: no fim da preparacao, toca o ataque e passa ao estado 1. Nomes sao hipoteses. */
#include "../include/function_names.h"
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

extern char D_003DE390[];
extern char D_003DE3A8[];
extern char D_003DE210[];
extern char D_003F8DF8[];
extern s32 FUN_001f5ef0(State *, s32, char *, s32);

extern S32Ref D_003F7F60;
extern S32Ref D_003F736C;
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void *, f32);
extern void debug_print(s32, char *, ...);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* nivel da magia: o global de teste vale so de 1 a 5 */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.v >= 1 && D_003F7F60.v <= 5)
        return D_003F7F60.v;
    return l;
}

static inline s32 st_done(State *s) { return s->len < D_003F736C.v - s->start; }

void FUN_0022e1c8(Self *self)
{
    void *anim;
    State *s = &self->st;

    if (st_done(s) == 1) {
        FUN_001f4ba0(self->o, D_003DE390, D_003DE3A8, 1, 0x803, &anim, 0.2f);
        debug_print(0x800000, D_003DE210, 0x12, level(self));
        FUN_001f5ef0(s, 1, D_003F8DF8, 0x12);
    }
}
