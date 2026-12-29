/* FUN_002415a8 (SpellBirdOfPrey): construtor: corda, animação de início, modelo e textura do gancho. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
asm(".extern D_003F9028, 4");

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Weapon {
    char p00[0xC];
    VE *vt;                 /* 0x0C */
} Weapon;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 ang;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 slot;               /* 0x368 */
    char p36C[0x2C4];
    s32 f630;               /* 0x630 */
    char p634[0xF8];
    Weapon *weapon[22];     /* 0x72C */
    s32 cur;                /* 0x784 */
    s32 f788;               /* 0x788 */
    s32 f78C;               /* 0x78C */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Mat { V3 x, y, z, p; } Mat;
typedef struct Node { V3 pos; V3 vel; } Node;

/* corda (sistema de pontos) */
typedef struct Rope {
    s32 n;                  /* 0x00 */
    s32 f4;
    f32 len;                /* 0x08 */
    char p0C[8];
    Node *nodes;            /* 0x14 */
    V3 target;              /* 0x18 */
    s32 state;              /* 0x24 */
    char p28[0x58];
} Rope;

typedef struct SpellBirdOfPrey {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    Rope rope;              /* 0x34 */
    s32 end;                /* 0xB4 */
    void *anim;             /* 0xB8 */
    void *model;            /* 0xBC */
    void *tex;              /* 0xC0 */
    Actor *target;          /* 0xC4: handle */
    s32 trail;              /* 0xC8 */
} SpellBirdOfPrey;

typedef SpellBirdOfPrey Self;

extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);

typedef struct Clock { s32 t; } Clock;
extern Clock D_003F736C;
extern VE D_003BB598[];
extern struct { char *s; } D_003F9028;
extern char D_003DFE80[], D_003DFE90[];
extern void Spell_construct(Self *, s32, Actor *, Def *, s32);
extern void FUN_00196dc0(Rope *, s32, f32, f32, f32, f32);
extern void handle_set(Actor **, void *);
extern void *lump_get_entry(void *, char *, s32);

static inline void h_init(Actor **h, void *o) { *h = 0; handle_set(h, o); }

Self *SpellBirdOfPrey_construct(Self *self, s32 a1, s32 a2, s32 lvl, Actor *o, Def *def)
{
    Spell_construct(self, lvl, o, def, 1);
    self->state = 0;
    self->vt = D_003BB598;
    FUN_00196dc0(&self->rope, 100, 10.0f, 288.0f, 100.0f, 0.5f);
    self->end = 0;
    self->anim = 0;
    self->model = 0;
    self->tex = 0;
    h_init(&self->target, 0);
    self->trail = 0;
    self->end = D_003F736C.t + FUN_001f4ba0(o, 0, D_003F9028.s, 1, 0x806, &self->anim, 0.02f);
    self->model = lump_get_entry(*o->names, D_003DFE80, 1);
    self->tex = lump_get_entry(*o->names, D_003DFE90, 1);
    return self;
}
