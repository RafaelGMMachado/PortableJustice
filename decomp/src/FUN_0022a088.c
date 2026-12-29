/* FUN_0022a088 (SpellSupersonicEvade): estado 1: se o alvo ainda vale, cria o efeito FUN_001effd8 contra ele; senao,
   cria sem alvo e devolve parte do medidor. Encerra. Nomes sao hipoteses. */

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

typedef struct Forced { s32 n; } Forced;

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

extern Forced D_003F7F60;

extern s32 D_003A9DE8[];

extern void *handle_target(Handle *);

extern s64 actor_get_flags(void *);

extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);

extern void FUN_0019f538(Self *);

extern char D_003D8ED0[];

extern char D_003F8990[];

extern s32 FUN_001effd8(void *, void *, s32, s32, f32);

extern void FUN_0022a2c0(Self *);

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

void FUN_0022a088(Self *self)
{
    Handle *h = &self->target;

    if (h->p && !(actor_get_flags(handle_target(h)) & 0x800000)) {
        Actor *o = self->o;
        void *t = handle_target(h);
        s32 lvl = level(self);
        s32 end = self->f1C;

        end += (s32)(stat(self, D_003D8ED0) * 60.0f);
        FUN_001effd8(o, t, lvl, end, stat(self, D_003F8990));
        FUN_0022a2c0(self);
    } else {
        FUN_001effd8(self->o, 0, level(self), 0, 0.0f);
        FUN_0019f538(self);
        FUN_0022a2c0(self);
    }
}
