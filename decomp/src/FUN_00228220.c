/* FUN_00228220 (SpellPinball): estado 2: se acertou alguem, volta o dono ao ponto de partida, com rastro e som. Encerra.
   Nomes sao hipoteses. */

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

extern s32 FUN_001a43f8(void *, void *, f32);

extern void FUN_001346e8(void *, void *, V3 *, V3 *);

extern char D_006C6010[];

extern void FUN_002274c8(Self *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* chamadas virtuais do ator */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline void o_set_pos(void *o, V3 *p) { VE *e = VENT(o, 0x10); ((void (*)(void *, V3 *))e->f)((char *)o + e->d, p); }

/* metodo 2 da propria magia: encerra */
#define spell_end(s) ((void (*)(void *))(s)->vt[2].f)((char *)(s) + (s)->vt[2].d)

static inline void draw(void *fx, Actor *o, V3 *to) { FUN_001346e8(fx, o, o_pos(o), to); }

void FUN_00228220(Self *self)
{
    if (self->hits) {
        FUN_002274c8(self);
        draw(D_006C6010, self->o, &self->home);
        o_set_pos(self->o, &self->home);
        FUN_001a43f8(self->sound, self->o, 1.0f);
    }
    spell_end(self);
}
