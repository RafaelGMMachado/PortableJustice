/* FUN_0022eff0 (SpellCage): procura um alvo se nao tiver e guarda onde a jaula vai cair. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/target_mask.h"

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

extern void handle_set(Handle *, void *);
extern void *handle_target(Handle *);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
#ifdef __mips__
extern Actor *FUN_001f4d80(Actor *, f32, s32, f32, s32, f32, s64, s32);
#else
extern Actor *FUN_001f4d80(Actor *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }

static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline s32 hnull(Handle *h)
{
    s32 r = 0;

    if (!h->p || !h->p->obj)
        r = 1;
    return r;
}

void FUN_0022eff0(Self *self)
{
    if (hnull(&self->target)) {
#ifdef __mips__
        Actor *t = FUN_001f4d80(self->o, 6.0f, 0, 360.0f, 1, 85.0f, (s64)0x8000 << 21, 0);
#else
        Actor *t = FUN_001f4d80(self->o, 0, 1, (s64)0x8000 << 21, 0, 6.0f, 360.0f, 85.0f);
#endif

        if (t)
            handle_set(&self->target, t);
    }
    if (hnull(&self->target)) {
        V3 pos;
        V3 tmp;
        V3 dir;
        V3 *p = o_pos(self->o);

        {
            Actor *o = self->o;

            v3_set(&dir, FUN_00142c98(o->yaw), FUN_00142d50(o->yaw), 0.0f);
        }
        v3_mul(&tmp, &dir, 0.1f);
        v3_add(&pos, p, &tmp);
        self->pos = pos;
    } else {
        self->pos = *o_pos(handle_target(&self->target));
    }
}
