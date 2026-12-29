/* FUN_002276a8 (SpellPinball): vira o dono para o alvo i. Nomes sao hipoteses. */

#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Handle { void *p; } Handle;

typedef struct Weapon {
    char p00[0xC];
    VE *vt;                 /* 0x0C */
} Weapon;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0x28];
    char *name;             /* 0x02C */
    char p030[0x78];
    char pool[0x10C];       /* 0x0A8 */
    struct Node *lock;      /* 0x1B4 */
    char p1B8[0xA8];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x18];
    s32 f3F8;               /* 0x3F8 */
    char p3FC[0x330];
    Weapon *weapon[22];     /* 0x72C */
    s32 cur;                /* 0x784 */
    s32 f788;               /* 0x788 */
    s32 f78C;               /* 0x78C */
} Actor;

typedef struct Node {
    struct Node *next;
    s32 f4, f8;
    Actor *obj;             /* 0x0C */
} Node;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef void *(*PFP)(void *);

typedef struct SpellPinball {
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
    s32 state;              /* 0x30 */
    s32 end;                /* 0x34 */
    s32 timer;              /* 0x38 */
    s32 max;                /* 0x3C */
    s32 count;              /* 0x40 */
    s32 hits;               /* 0x44 */
    s32 cur;                /* 0x48 */
    s32 back;               /* 0x4C */
    Handle target[10];      /* 0x50 */
    V3 home;                /* 0x78 */
    V3 from;                /* 0x84 */
    void *anim;             /* 0x90 */
    void *sound;            /* 0x94 */
} SpellPinball;

typedef SpellPinball Self;

extern void *handle_target(Handle *);

extern f32 sqrtf(f32);  /* FUN_0036e610 */

extern f32 lib_acosf(f32); /* acosf */

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* chamadas virtuais do ator */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline void o_set_yaw(void *o, s16 a) { VE *e = VENT(o, 0x20); ((void (*)(void *, s16))e->f)((char *)o + e->d, a); }

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline void v3_sub(V3 *r, V3 *a, V3 *b) { v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline void v3_scale(V3 *v, f32 s) { v->x *= s; v->y *= s; v->z *= s; }

static inline f32 v3_len(V3 *v) { return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z); }

void FUN_002276a8(Self *self, s32 i)
{
    __SIZE_TYPE__ n = i * sizeof(Handle) + (__SIZE_TYPE__)self;

    if (((Self *)n)->target[0].p) {
        V3 d;
        f32 a;

        v3_sub(&d, o_pos(handle_target(((Self *)n)->target)), o_pos(self->o));
        v3_scale(&d, 1.0f / v3_len(&d));
        a = lib_acosf(d.x);
        if (d.y < 0.0f)
            a = 6.2831855f - a;
        n = (s32)(a * 10430.378f);
        o_set_yaw(self->o, (s16)n);
    }
}
