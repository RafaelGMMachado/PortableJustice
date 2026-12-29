/* FUN_00208430 (SpellBatSwarm), estado 1: segue o projétil e, quando ele bate, cria o enxame no lugar e passa ao estado
 * 2. Nomes são hipóteses. */
#include "../include/function_names.h"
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

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }

static inline void self_v(SpellBatSwarm *self, s32 off)
{
    VE *e = (VE *)(self->vt + off);

    ((void (*)(void *))e->f)((char *)self + e->d);
}

typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);

/* Nível da magia: o global de teste vale só de 1 a 5. */
static inline s32 level(SpellBatSwarm *self)
{
    s32 v = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        v = D_003F7F60.n;
    return v;
}

typedef struct Weapon {
    char p0[0x14];
    s32 hit;                /* 0x14 */
    s32 hitActor;           /* 0x18 */
} Weapon;
typedef struct Proj {
    char *vt;               /* 0x00 */
    char p4[0x54];
    Weapon *weapon;         /* 0x58 */
    char p5C[0x58];
    s16 life;               /* 0xB4 */
} Proj;

extern char D_003D8ED0[];
extern V3 D_006BC8F0;

extern void *handle_target(Handle *);
extern void handle_set(Handle *, void *);
extern void FUN_00182110(void *);
extern void *FUN_0017b380(s32);
extern void *FUN_00208b20(SpellBatSwarm *);
extern void *BatFlock_construct(void *, V3 *, void *, V3 *, s32, s32);

/* std::min por referência */
static inline s32 *imin(s32 *a, s32 *b) { return *b < *a ? b : a; }

static inline f32 stat(SpellBatSwarm *self, void *tbl, s32 lv)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)lv]);
}

void FUN_00208430(SpellBatSwarm *self)
{
    Handle *h = &self->shot;
    Proj *shot = handle_target(h);

    if (shot && shot->life > 0) {
        s32 lv, time, bats;
        s32 t, cap;

        self->pos = *o_pos(shot);
        /* sem código: impede o gcse de guardar &self->pos num registrador salvo */
        asm("" : "=r"(self) : "0"(self));
        if (!shot->weapon->hit)
            return;
        if (shot->weapon->hitActor)
            self->follow = 1;
        lv = level(self);
        bats = lv * 10;
        t = stat(self, D_003D8ED0, lv) * 60.0f;
        cap = 210;
        time = *imin(&t, &cap);
        FUN_00182110(shot);
        handle_set(h, 0);
        self->v58 = D_006BC8F0;
        {
            void *mem = FUN_0017b380(0x220);

            handle_set(&self->swarm, BatFlock_construct(mem, &D_006BC8F0, FUN_00208b20(self), &self->pos, bats, time));
        }
        self->state = 2;
        self->time = 0;
        self->limit = 600;
    } else {
        self_v(self, 0x10);
    }
}
