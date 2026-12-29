/* FUN_00208610 (SpellBatSwarm), estado 2: solta as ondas do efeito, dá ao enxame um alvo novo quando o atual cai e fere o
 * alvo a cada 15 quadros. Nomes são hipóteses. */
#include "../include/function_names.h"
asm(".extern D_003F736C, 4");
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

typedef struct Bat {
    V3 pos;                 /* 0x00 */
    char pC[0x14];
    s32 state;              /* 0x20 */
    s32 time;               /* 0x24 */
} Bat;

/* enxame criado pela magia SpellBatSwarm */
typedef struct BatSwarm {
    char p0[0x120];
    Handle target;          /* 0x120 */
    Bat *bat[51];           /* 0x124 */
    s32 n;                  /* 0x1F0 */
} BatSwarm;

typedef void *(*PFP)(void *);
typedef s32 (*PFI)(void *);
typedef f32 (*PFF)(void *);

#define VENT(v, off) ((VE *)(*(char **)(v) + (off)))
static inline V3 *o_pos(void *o) { VE *e = VENT(o, 0x8); return ((PFP)e->f)((char *)o + e->d); }
static inline f32 o_tall(void *o) { VE *e = VENT(o, 0x38); return ((PFF)e->f)((char *)o + e->d); }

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
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

static inline f32 stat(SpellBatSwarm *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

extern s32 D_003F736C;
extern char D_003D8E50[], D_003F89A8[];

extern void *handle_target(Handle *);
extern void FUN_002089a8(SpellBatSwarm *, V3 *, f32);
extern s32 FUN_00205c80(BatSwarm *);
extern void *FUN_00208b20(SpellBatSwarm *);
extern void FUN_00205cd8(BatSwarm *, void *);
extern s32 FUN_00205cf8(BatSwarm *);
extern f32 FUN_0019f790(SpellBatSwarm *);
extern s32 FUN_001acb98(void *, void *);
extern void FUN_001acd30(void *, void *, void *);
#ifdef __mips__
extern s32 FUN_00163408(void *, void *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);
#endif

static inline s32 irand(SpellBatSwarm *r)
{
    r->seed = r->seed * 0x19660D + 0x3C6EF35F;
    return r->seed >> 16;
}

static inline f32 frand(SpellBatSwarm *r) { return irand(r) * (1.0f / 65536.0f); }

static inline s32 swarm_done(BatSwarm *s)
{
    Bat *b = s->bat[s->n - 1];
    s32 r = 0;

    if (b->state == 2 && b->time < 0)
        r = 1;
    return r;
}

void FUN_00208610(SpellBatSwarm *self)
{
    BatSwarm *swarm;

    if (self->waves < 7) {
        if (self->follow) {
            Handle *h = &self->target;

            if (self->target.p) {
                self->pos = *o_pos(handle_target(h));
                self->pos.z += o_tall(handle_target(h)) * 0.5f;
            }
        }
        FUN_002089a8(self, &self->pos, self->radius);
        self->radius += 1.0f;
        if (self->range * 0.4f < self->radius) {
            self->radius = 10.0f;
            self->waves++;
        }
    }
    swarm = handle_target(&self->swarm);
    if (FUN_00205c80(swarm))
        FUN_00205cd8(swarm, FUN_00208b20(self));
    if (FUN_00205cf8(swarm) && self->target.p) {
        s32 step = 15;

        if (D_003F736C % step == 0) {
            u32 flags = 0x8000020;
            f32 dmg = FUN_0019f790(self) / 60.0f;
            f32 dmg2 = dmg * stat(self, D_003D8E50) + dmg;
            Handle *h = &self->target;

            if (FUN_001acb98(self->o, self->def->name))
                flags = 0x8000120;
            FUN_001acd30(handle_target(h), self->o, self->def->name);
            if (frand(self) < stat(self, D_003F89A8))
                flags |= 0x800;
#ifdef __mips__
            FUN_00163408(handle_target(h), self->o, dmg * step, dmg2 * step, flags, 0, 0, 0, 0);
#else
            FUN_00163408(dmg * step, dmg2 * step, handle_target(h), self->o, flags, 0, 0, 0, 0);
#endif
        }
    }
    if (swarm_done(swarm) || self->time > self->limit)
        self_v(self, 0x10);
}
