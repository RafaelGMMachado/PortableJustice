/* FUN_00207d38: construtor de SpellBatSwarm (base FUN_0019f2c8): zera os handles e vetores, toca a animação de arremesso
 * e lê o alcance da tabela da magia. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003F8B48, 4");
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Slot { void *anim; char p4[0x1C]; } Slot;

typedef struct Pool {
    char p0[4];
    s8 n;                   /* 0x04 */
    char p5;
    u16 flags;              /* 0x06 */
    Slot s[1];              /* 0x08 */
} Pool;

typedef struct Owner {
    char *vt;               /* 0x000 */
    char p4[0xA4];
    Pool pool;              /* 0x0A8 */
    char pD0[0x190];
    char **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x3A4];
    s32 action;             /* 0x784 */
} Owner;

typedef struct Info {
    char p0[0x48];
    u8 kind;                /* 0x48 */
} Info;

typedef struct Def {
    char p0[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Handle { void *p; } Handle;

typedef struct SpellBatSwarm {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    char *vt;               /* 0x2C */
    s32 state;              /* 0x30 */
    s32 time;               /* 0x34 */
    s32 limit;              /* 0x38 */
    s32 waves;              /* 0x3C */
    f32 radius;             /* 0x40 */
    f32 range;              /* 0x44 */
    s32 follow;             /* 0x48 */
    Handle swarm;           /* 0x4C */
    Handle target;          /* 0x50 */
    Handle shot;            /* 0x54 */
    V3 v58;                 /* 0x58 */
    V3 v64;                 /* 0x64 */
    V3 pos;                 /* 0x70 */
    void *anim;             /* 0x7C */
    s32 ev;                 /* 0x80 */
} SpellBatSwarm;

typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);

/* Nível da magia: o global de teste vale só de 1 a 5. */
static inline s32 level(SpellBatSwarm *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

static inline f32 stat(SpellBatSwarm *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

extern s32 D_003F8B48;
extern char D_003B94B0[], D_003DBA98[], D_003DBAB0[], D_003F8978[];

extern void *Spell_construct(SpellBatSwarm *, s32, Owner *, s32, s32);
extern void handle_set(Handle *, void *);
extern s32 FUN_001f4ba0(void *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);

static inline void h_init(Handle *h)
{
    h->p = 0;
    handle_set(h, 0);
}
static inline void h_set(Handle *h, void *o) { handle_set(h, o); }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

SpellBatSwarm *SpellBatSwarm_construct(SpellBatSwarm *self, s32 a1, s32 a2, s32 level, Owner *owner, s32 def)
{
    Spell_construct(self, level, owner, def, 1);
    self->vt = D_003B94B0;
    h_init(&self->swarm);
    h_init(&self->target);
    h_init(&self->shot);
    v3_set(&self->v58, 0.0f, 0.0f, 0.0f);
    v3_set(&self->v64, 0.0f, 0.0f, 0.0f);
    v3_set(&self->pos, 0.0f, 0.0f, 0.0f);
    self->state = 0;
    FUN_001f4ba0(self->o, D_003DBA98, D_003DBAB0, 0, 0x802, &self->anim, 0.05f);
    self->ev = FUN_00108660(self->anim, 3, self->o->f3DC ? 0.3f : 0.56666666f);
    h_set(&self->swarm, 0);
    h_set(&self->target, 0);
    h_set(&self->shot, 0);
    self->waves = 0;
    self->radius = 10.0f;
    self->range = stat(self, D_003F8978) * 12.0f;
    self->follow = 0;
    D_003F8B48 = 1;
    return self;
}
