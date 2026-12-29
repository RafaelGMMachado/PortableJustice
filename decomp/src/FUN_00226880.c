/* FUN_00226880 (SpellFlurryoffists): construtor: tempos dos sete socos, animacao e quatro rastros no dono.
   Nomes sao hipoteses. */

#include "../include/function_names.h"
asm(".extern D_003F8D48, 4");

#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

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

typedef struct StrRef { char *p; } StrRef;

typedef struct SpellFlurryoffists {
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
    s32 count;              /* 0x30 */
    s32 frames;             /* 0x34 */
    s32 hit;                /* 0x38 */
    f32 time[7];            /* 0x3C: instante de cada soco */
    s32 event;              /* 0x58 */
    void *anim;             /* 0x5C */
} SpellFlurryoffists;

typedef SpellFlurryoffists Self;

extern void Spell_construct(Self *, s32, Actor *, Def *, s32);

extern s32 FUN_001f4ba0(void *, char *, char *, s32, s32, void *, f32);

extern s32 FUN_00108660(void *, s32, f32);

extern s32 FUN_001085f8(void *);

extern StrRef D_003F8D48;

extern VE D_003BA540[];

extern void FUN_00122e68(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32);

#define trail(o, t, a, b, c, d, e, f) FUN_00122e68(o, t, a, b, c, d, e, f, 0.2f, 1.0f, 1.0f, 0x60)

Self *SpellFlurryoffists_construct(Self *self, s32 a1, s32 a2, s32 lvl, Actor *o, Def *def)
{
    s32 i;
    s32 t;
    Actor *w;

    Spell_construct(self, lvl, o, def, 1);
    self->vt = D_003BA540;
    self->time[0] = 0.4f;
    self->time[1] = 0.7f;
    self->time[2] = 1.2f;
    self->time[3] = 1.83333f;
    self->time[4] = 2.4f;
    self->time[5] = 3.46666f;
    self->time[6] = 4.33333f;
    self->hit = 0;
    for (i = 0; i < 7; i++)
        self->time[i] *= 0.5f;
    self->count = 0;
    self->frames = FUN_001f4ba0(self->o, D_003F8D48.p, D_003F8D48.p, 0, 0x802, &self->anim, 0.05f);
    if (self->anim)
        self->event = FUN_00108660(self->anim, 3, self->time[0]);
    t = FUN_001085f8(self->anim);
    w = self->o;
    trail(w, t, 4, 6, 1000, 0x40, 0xF, 0xF);
    w = self->o;
    trail(w, t, 5, 7, 1000, 0x40, 0xF, 0xF);
    w = self->o;
    trail(w, t, 6, 2, 250, 0x66, 0x66, 0);
    w = self->o;
    trail(w, t, 7, 3, 250, 0x66, 0x66, 0);
    self->f18 = 4;
    return self;
}
