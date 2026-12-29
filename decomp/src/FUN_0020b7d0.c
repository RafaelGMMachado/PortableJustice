/* FUN_0020b7d0: posição da mão do ator, 6 unidades à frente. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Mat { V3 x, y, z, p; } Mat;
typedef struct Node { V3 pos; V3 vel; } Node;

/* Corda (sistema de pontos). */
typedef struct Rope {
    s32 n;              /* 0x00 */
    s32 f4;
    f32 len;            /* 0x08 */
    char pC[8];
    Node *nodes;        /* 0x14 */
    V3 target;          /* 0x18 */
    s32 state;          /* 0x24 */
    char p28[0x58];
} Rope;

typedef struct Clip { s32 f0; s32 frames; } Clip;
typedef struct Track {
    Clip *clip;         /* 0x00 */
    char p4[0x14];
    f32 t;              /* 0x18 */
    char p1C[4];
} Track;

typedef struct Anim {
    s32 f0;
    s8 n;               /* 0x04 */
    char p5;
    u16 flags;          /* 0x06 */
    Track tracks[1];    /* 0x08 */
} Anim;

typedef struct V2 { f32 x, y; } V2;

typedef struct Actor {
    void *vt;           /* 0x000 */
    s16 ang;            /* 0x004 */
    char p6[0xA];
    u8 f10;             /* 0x010 */
    char p11[7];
    V2 half;            /* 0x018 */
    char p20[0xC];
    char *name;         /* 0x02C */
    char p30[0x3C];
    s32 f6C;            /* 0x06C */
    char p70[0x38];
    Anim anim;          /* 0x0A8 */
    char pD0[0x190];
    void **bank;        /* 0x260 */
    char p264[0x178];
    s32 f3DC;           /* 0x3DC */
} Actor;

/* SpellGrappleClaw. */
typedef struct Claw {
    s32 f0;
    u32 seed;           /* 0x04 */
    s32 level;          /* 0x08 */
    char *power;        /* 0x0C */
    Actor *owner;       /* 0x10 */
    s32 f14;
    s32 kind;           /* 0x18 */
    s32 f1C;
    s32 timer;          /* 0x20 */
    char p24[8];
    VE *vt;             /* 0x2C */
    void *model;        /* 0x30 */
    void *chain;        /* 0x34 */
    f32 delay;          /* 0x38 */
    s32 end;            /* 0x3C */
    s32 state;          /* 0x40 */
    Actor *target;      /* 0x44 */
    V3 pos;             /* 0x48 */
    Rope rope;          /* 0x54 */
    s32 trail;          /* 0xD4 */
    s32 flying;         /* 0xD8 */
    s32 fired;          /* 0xDC */
    s32 fE0;
    Clip *clip;         /* 0xE4 */
    s32 fE8;
    f32 dist;           /* 0xEC */
    s32 fF0;
    s32 tries;          /* 0xF4 */
} Claw;

typedef void *(*PFP)(void *);
typedef f32 (*PFF)(void *);
typedef s32 (*PFI)(void *);
typedef void (*PFVS)(void *, s16);
typedef void (*PFVI)(void *, s32);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
/* Chamadas virtuais (vtable do g++ 2.95: s16 d, s16 i, função) */
static inline void *vptr(void *o, s32 off) { VE *e = VENT(o, off); return ((PFP)e->f)((char *)o + e->d); }
static inline s32 vint(void *o, s32 off) { VE *e = VENT(o, off); return ((PFI)e->f)((char *)o + e->d); }
static inline f32 vflt(void *o, s32 off) { VE *e = VENT(o, off); return ((PFF)e->f)((char *)o + e->d); }
#define POS(o) ((V3 *)vptr(o, 0x8))
#define ANG(o) vint(o, 0x18)
#define RADIUS(o) vflt(o, 0x28)
#define TALL(o) vflt(o, 0x38)
#define DRAWER(o) vptr(o, 0x138)

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
static inline void v3_add(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }
static inline void v3_mul(V3 *r, V3 *a, f32 s) { v3_set(r, a->x * s, a->y * s, a->z * s); }

extern f32 sqrtf(f32);
extern f32 FUN_00142c98(s32);
extern f32 FUN_00142d50(s32);
extern void *handle_target(void *);
extern s64 actor_get_flags(void *);
static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

extern void FUN_0017e2c0(void *, V3 *, s32, void *, s32, V3 *, s32, f32);

V3 FUN_0020b7d0(Claw *self)
{
    V3 r;
    V3 pos; /* depois serve de deslocamento */

    v3_set(&r, 0.0f, 0.0f, 0.0f);
    {
        void *skel = vptr(DRAWER(self->owner), 0x10);

        pos = *POS(self->owner);
        FUN_0017e2c0(skel, &pos, ANG(self->owner), &self->owner->anim, 0, &r, 0, 1.0f);
    }
    {
        V3 dir;

        v3_set(&dir, FUN_00142c98(ANG(self->owner)), FUN_00142d50(ANG(self->owner)), 0.0f);
        v3_mul(&pos, &dir, 6.0f);
        v3_add(&r, &r, &pos);
    }
    return r;
}
