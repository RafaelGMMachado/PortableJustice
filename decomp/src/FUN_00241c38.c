/* FUN_00241c38 (SpellBirdOfPrey): estado 1: a corda chega ao alvo e começa a puxar o dono. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
asm(".extern D_003F902C, 4");
asm(".extern D_003F903C, 4");
asm(".extern D_003F9040, 4");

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

extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);

extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);

extern s32 D_003F736C;
extern char *D_003F902C, *D_003F903C, *D_003F9040;
extern void FUN_00242338(Self *);
extern void FUN_00241d40(Self *);
extern void FUN_00242208(Self *);
extern void FUN_001977c8(Rope *, f32);

void FUN_00241c38(Self *self)
{
    FUN_00242338(self);
    FUN_00241d40(self);
    FUN_00242208(self);
    if (D_003F736C == self->end) {
        self->end = D_003F736C + FUN_001f4ba0(self->o, 0, D_003F902C, 1, 0x806, &self->anim, 0.02f) / 2;
        FUN_001977c8(&self->rope, 0.05f);
        FUN_001a43f8(lump_get_entry(*self->o->names, D_003F903C, 1), self->o, 1.0f);
        FUN_001a43f8(lump_get_entry(*self->o->names, D_003F9040, 1), self->o, 1.0f);
        self->state = 2;
    }
}
