/* FUN_0022a2c0 (SpellSupersonicEvade): fim da magia: solta o alvo e, se a arma atual do dono aceita, zera +0x78C.
   Nomes sao hipoteses. */

#include "../include/function_names.h"
#include "../include/common.h"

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

typedef struct SpellSupersonicEvade {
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
    s32 wait;               /* 0x34 */
    Handle target;          /* 0x38 */
} SpellSupersonicEvade;

typedef SpellSupersonicEvade Self;

extern void handle_set(Handle *, void *);

/* metodo 2 da propria magia: encerra */
#define spell_end(s) ((void (*)(void *))(s)->vt[2].f)((char *)(s) + (s)->vt[2].d)

static inline s32 weapon_ready(Weapon *w, s32 a)
{
    VE *e = &w->vt[5];

    return ((s32 (*)(void *, s32))e->f)((char *)w + e->d, a);
}

void FUN_0022a2c0(Self *self)
{
    Actor *o;

    handle_set(&self->target, 0);
    o = self->o;
    if (weapon_ready(o->weapon[o->cur], 0))
        o->f78C = 0;
    spell_end(self);
}
