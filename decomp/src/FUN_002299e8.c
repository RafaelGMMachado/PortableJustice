/* FUN_002299e8 (SpellStep): estado 0: toca a preparacao e, quando ela acaba, guarda a posicao de saida.
   Nomes sao hipoteses. */

asm(".extern D_003F8D78, 4");

#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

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

typedef void *(*PFP)(void *);

typedef struct SpellStep {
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
    f32 range;              /* 0x30 */
    V3 last;                /* 0x34 */
    V3 pos;                 /* 0x40 */
    V3 start;               /* 0x4C */
    s32 state;              /* 0x58 */
    s32 end;                /* 0x5C */
} SpellStep;

typedef SpellStep Self;

extern s32 D_003F736C;

extern s32 FUN_001f4ba0(void *, char *, char *, s32, s32, void *, f32);

extern StrRef D_003F8D78;

extern void FUN_00228f68(Self *, V3 *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))

/* chamadas virtuais do ator */
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

void FUN_002299e8(Self *self)
{
    if (!self->end) {
        s32 k = FUN_001f4ba0(self->o, D_003F8D78.p, D_003F8D78.p, 1, 0x802, 0, 0.05f);

        self->end = D_003F736C + k;
        FUN_00228f68(self, o_pos(self->o));
    } else if (D_003F736C >= self->end) {
        self->end = 0;
        self->start = *o_pos(self->o);
        self->state = 1;
    }
}
