/* FUN_00228dd0 (SpellStep): construtor: zera as posicoes e calcula o alcance (no maximo 420). Nomes sao hipoteses. */

#include "../include/function_names.h"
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

typedef struct Forced { s32 n; } Forced;

typedef struct S32Ref { s32 v; } S32Ref;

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

extern Forced D_003F7F60;

extern s32 D_003A9DE8[];

extern void Spell_construct(Self *, s32, Actor *, Def *, s32);

extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);

extern char D_003F8978[];

extern VE D_003BA708[];

extern S32Ref D_003F736C;

static inline f32 fmin_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = b < a ? b : a;
#endif
    return r;
}

static inline void v3_zero(V3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

/* Valor do poder no nivel atual. */
static inline f32 stat(Self *self, char *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

Self *SpellStep_construct(Self *self, s32 a1, s32 a2, s32 lvl, Actor *o, Def *def)
{
    Spell_construct(self, lvl, o, def, 1);
    self->vt = D_003BA708;
    self->range = 0.0f;
    v3_zero(&self->last);
    v3_zero(&self->pos);
    v3_zero(&self->start);
    self->state = 0;
    self->end = 0;
    self->range = fmin_s(stat(self, D_003F8978) * 12.0f, 420.0f);
    self->f20 = D_003F736C.v;
    return self;
}
