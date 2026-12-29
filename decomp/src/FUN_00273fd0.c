/* FUN_00273fd0: construtor do ator animado (base FUN_00188550), com o pool de 8 animacoes em 0xA8.
 * Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VE { s16 d; s16 i; void *f; };

typedef struct Slot {
    s32 x0, x4;
    char p8[0x14];
    s16 h1C;
    char p1E[2];
} Slot;                     /* 0x20 */
typedef struct Pool {
    s32 x0;
    s8 n, max;
    s16 flags;
    Slot e[8];
} Pool;                     /* 0x108 */

typedef struct Member58 {
    char *vt;               /* 0x00 */
    char p4[4];
    f32 f8;                 /* 0x08 */
    f32 fC;                 /* 0x0C */
    s32 x10;                /* 0x10 */
    s32 x14;                /* 0x14 */
    s32 x18;                /* 0x18 */
    s16 h1C;                /* 0x1C */
    s8 b1E;                 /* 0x1E */
    f32 f20;                /* 0x20 */
    s32 x24, x28, x2C;      /* 0x24 */
    s16 h30;                /* 0x30 */
    V3 v34;                 /* 0x34 */
    V3 v40;                 /* 0x40 */
    s16 h4C;                /* 0x4C */
} Member58;

typedef struct Obj {
    char *vt;               /* 0x000 */
    s16 h4;                 /* 0x004 */
    char p6[0x52];
    Member58 m58;           /* 0x058 */
    Pool pool;              /* 0x0A8 */
    s16 h1B0;               /* 0x1B0 */
    s32 x1B4, x1B8;
    char p1BC[0x14];
    s64 l1D0;               /* 0x1D0 */
    s8 b1D8, b1D9;
    s32 x1DC;
    f32 f1E0, f1E4;
    s16 h1E8, h1EA, h1EC;
    f32 f1F0;
    s16 h1F4;
    s32 x1F8, x1FC;
    u8 b200, b201;
    s16 h202;
    s32 x204;
    s16 h208;
    s32 x20C, x210, x214, x218;
    char p21C[0x24];
    s32 x240;
    s16 h244, h246, h248;
    V3 v24C;
    f32 f258;
    s16 h25C;
    char **res;             /* 0x260 */
    char p264[4];
    char m268[0x30];
    char m298[0xA8];
    char m340[0xC];
    char m34C[0x18];
} Obj;

extern char D_003BD3A8[], D_003BD430[];
extern struct { s32 v; } D_003F736C;
extern u8 D_003FAC50;
extern char D_003F96E8[], D_003F96F0[], D_003E3968[], D_003F96F8[], D_003F9700[], D_003F9708[];

extern Obj *GameObject_construct_00188550(Obj *, void *, V3 *, s32);
extern void ICreature_construct_003941f0(Member58 *);
extern char *StandardModel_construct_002bf378(char *);
extern void *CreatureBehavior_construct_00273ee0(char *, Obj *);
extern char *StandardEffects_construct_002bf958(char *);
extern void *StandardExternalForce_construct_002b6ba8(char *);
extern void FUN_00188498(char **, char *);
extern void FUN_00106570(Pool *);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);
extern s32 FUN_00188b10(Obj *, char *, s32);
extern void FUN_00258c58(Obj *);
extern s32 FUN_001889d8(Obj *, char *, s32);

static inline void v3zero(V3 *v) { v->x = 0; v->y = 0; v->z = 0; }

static inline void slot_init(Slot *s)
{
    s->x0 = 0;
    s->x4 = 0;
    s->h1C = 0;
}
static inline void pool_init(Pool *p)
{
    Slot *s;
    s32 i;

    p->x0 = 0;
    s = p->e;
    for (i = 0; i != -1; i--) {
        slot_init(s);
        s++;
    }
    p->max = 1;
    {
        Slot *q = p->e + 1;
        s32 k;

        for (k = 6; k != -1; k--) {
            slot_init(q);
            q++;
        }
    }
    p->max = 8;
}

Obj *Creature_construct_00273fd0(Obj *self, char *name, BYREF_PARAM(V3, pos), s16 kind, char **res, s32 a5, char *a6, f32 r)
{ BYREF_LOCAL(V3, pos)
    GameObject_construct_00188550(self, name, &pos, a5);
    ICreature_construct_003941f0(&self->m58);
    //B
    self->m58.vt = D_003BD3A8;
    self->vt = D_003BD430;
    self->m58.f8 = 0;
    self->m58.fC = 0;
    self->m58.x10 = 0;
    self->m58.x18 = 0;
    self->m58.h1C = -1;
    self->m58.b1E = -1;
    self->m58.f20 = 1.2f;
    self->m58.x24 = 0;
    self->m58.x28 = 0;
    self->m58.x2C = 0;
    self->m58.h30 = 0;
    self->m58.v34 = pos;
    self->m58.v40 = pos;
    self->m58.h4C = 0;
    //E
    pool_init(&self->pool);
    self->h1B0 = 0;
    self->x1B4 = 0;
    self->x1B8 = 0;
    self->l1D0 = 0;
    self->b1D8 = 9;
    self->b1D9 = 4;
    self->x1DC = 0;
    self->f1E0 = r;
    self->f1E4 = r;
    self->h1E8 = 1;
    self->h1EA = 8;
    self->h1EC = 0;
    self->f1F0 = 1.0f;
    self->h1F4 = 1;
    self->x1F8 = D_003F736C.v;
    self->x1FC = 0;
    self->b200 = D_003FAC50++;
    self->b201 = 0;
    self->h202 = 0;
    self->x204 = 0;
    self->h208 = kind;
    self->x20C = 0;
    self->x210 = 0;
    self->x214 = 0;
    self->x218 = 0;
    self->x240 = 0;
    self->h244 = 300;
    self->h246 = 500;
    self->h248 = 0x4000;
    self->v24C = pos;
    self->f258 = 1000.0f;
    self->h25C = 600;
    self->res = res;
    StandardModel_construct_002bf378(self->m268);
    CreatureBehavior_construct_00273ee0(self->m298, self);
    StandardEffects_construct_002bf958(self->m340);
    StandardExternalForce_construct_002b6ba8(self->m34C);
    FUN_00188498(self->res, a6);
    FUN_00106570(&self->pool);
    self->h4 = kind;
    FUN_00188fd0(self, actor_get_flags(self) | 0x80000);
    {
        struct VE *e = (struct VE *)(self->vt + 8);
        V3 *p = ((V3 *(*)(void *))e->f)((char *)self + e->d);

        self->m58.fC = p->z;
        self->m58.x14 = 0;
    }
    if (FUN_00188b10(self, D_003F96E8, 0))
        self->b201 |= 1;
    if (FUN_00188b10(self, D_003F96F0, 0)) {
        self->b201 |= 8;
        FUN_00258c58(self);
    }
    {
        char *k = D_003E3968;

        if (FUN_001889d8(self, k, 0)) {
            self->x240 = FUN_001889d8(self, k, 0);
            FUN_00188fd0(self, actor_get_flags(self) | 0x8000000);
        }
    }
    if (FUN_001889d8(self, D_003F96F8, 0) || FUN_001889d8(self, D_003F9700, 0) || FUN_001889d8(self, D_003F9708, 0))
        self->l1D0 |= 0x80000;
    return self;
}
