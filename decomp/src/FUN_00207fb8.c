/* FUN_00207fb8 (SpellBatSwarm): quadro da magia: destrói-se se o dono caiu e, senão, roda o estado atual. Nomes são
 * hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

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

static inline void self_v(SpellBatSwarm *self, s32 off)
{
    VE *e = (VE *)(self->vt + off);

    ((void (*)(void *))e->f)((char *)self + e->d);
}

extern s32 D_003F75AC;
extern s64 actor_get_flags(void *);
extern void FUN_002080b0(SpellBatSwarm *);
extern void FUN_00208430(SpellBatSwarm *);
extern void FUN_00208610(SpellBatSwarm *);

void SpellBatSwarm_v4(SpellBatSwarm *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    if (D_003F75AC && ((actor_get_flags(self->o) & 0x800000) || self->o->action == 12)) {
        self_v(self, 0x10);
        return;
    }
    self->time++;
    switch (self->state) {
    case 0:
        FUN_002080b0(self);
        break;
    case 1:
        FUN_00208430(self);
        break;
    case 2:
        FUN_00208610(self);
        break;
    }
}
