/* FUN_0022f198 (SpellCage): atualiza a magia pelo estado atual. Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F736C, 4");

#include "../include/common.h"
#include "../include/ee_abi.h"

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

extern char D_003DE2D0[];
extern void FUN_0022e1c8(Self *);
extern void FUN_0022e338(Self *);
extern void FUN_0022ef88(Self *);
extern void FUN_0022eff0(Self *);

extern S32Ref D_003F736C;
extern void debug_print(s32, char *, ...);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* encerra a magia */
static inline void end(Self *self) { VE *e = &self->vt[2]; ((PFV)e->f)((char *)self + e->d); }

static inline void comp_10(Comp *c) { VE *e = &c->vt[2]; ((PFV)e->f)((char *)c + e->d); }

static inline u8 st_cur(State *s) { return s->cur; }

void SpellCage_v4(Self *self, BYREF_PARAM(V3, at))
{ BYREF_LOCAL(V3, at)
    s32 st;

    if (self->end && D_003F736C.v >= self->end) {
        end(self);
        return;
    }
    comp_10(self->o->f830);
    FUN_0022eff0(self);
    st = self->st.cur;
    switch (st_cur(&self->st)) {
    case 0:
        FUN_0022e1c8(self);
        break;
    case 1:
        FUN_0022e338(self);
        break;
    case 2:
        FUN_0022ef88(self);
        break;
    default:
        debug_print(0x1000, D_003DE2D0, D_003F736C.v, st);
        break;
    }
}
