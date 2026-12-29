/* FUN_002272b0 (SpellPinball): construtor: solta os dez alvos, guarda a posicao do dono e carrega o som.
   Nomes sao hipoteses. */

#include "../include/function_names.h"
asm(".extern D_003F8D5C, 4");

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

extern void Spell_construct(Self *, s32, Actor *, Def *, s32);

extern void handle_set(Handle *, void *);

extern void *lump_get_entry(char *, char *, s32);

extern char *D_003F8D5C;

extern VE D_003BA5D8[];

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* chamadas virtuais do ator */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static inline void h_ctor(Handle *h) { h->p = 0; handle_set(h, 0); }

Self *SpellPinball_construct(Self *self, s32 a1, s32 a2, s32 lvl, Actor *o, Def *def)
{
    Handle *h;
    s32 n;

    Spell_construct(self, lvl, o, def, 1);
    h = self->target;
    self->vt = D_003BA5D8;
    self->cur = -1;
    self->back = 1;
    self->state = 0;
    self->end = 0;
    self->timer = 0;
    self->max = 0;
    self->count = 0;
    self->hits = 0;
    n = 9;
    do {
        h_ctor(h);
        h++;
        n--;
    } while (n != -1);
    v3_zero(&self->home);
    v3_zero(&self->from);
    self->anim = 0;
    self->sound = 0;
    self->home = *o_pos(self->o);
    self->sound = lump_get_entry(self->o->names[0], D_003F8D5C, 1);
    return self;
}
