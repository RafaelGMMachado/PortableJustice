/* FUN_0020c790 (SpellLeapingFuryKick): escolhe o osso de cada golpe conforme o nível da magia. Nomes são hipóteses. */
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

typedef struct Hit { f32 time; u32 bone : 5; u32 b : 5; u32 c : 1; } Hit;

typedef struct SpellLeapingFuryKick {
    s32 f0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[0x18];
    char *vt;               /* 0x2C */
    s32 end;                /* 0x30 */
    s32 ev;                 /* 0x34 */
    void *anim;             /* 0x38 */
    Hit hit[6];             /* 0x3C */
    s32 count;              /* 0x6C */
    s32 cur;                /* 0x70 */
    void *x74;              /* 0x74 */
    void *x78;              /* 0x78 */
} SpellLeapingFuryKick;

typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;

/* Nível da magia: o global de teste vale só de 1 a 5. */
static inline s32 level(SpellLeapingFuryKick *self)
{
    s32 n = D_003F7F60.n;
    s32 l = self->level;

    return n >= 1 && n <= 5 ? n : l;
}

void FUN_0020c790(SpellLeapingFuryKick *self)
{
    switch (level(self)) {
    case 1:
        self->hit[0].bone = 0;
        self->hit[1].bone = 0;
        self->hit[2].bone = 1;
        break;
    case 2:
        self->hit[0].bone = 0;
        self->hit[1].bone = 0;
        self->hit[2].bone = 3;
        break;
    case 3:
        self->hit[0].bone = 0;
        self->hit[1].bone = 0;
        self->hit[2].bone = 3;
        self->hit[3].bone = 3;
        break;
    case 4:
        self->hit[0].bone = 0;
        self->hit[1].bone = 3;
        self->hit[2].bone = 3;
        self->hit[3].bone = 3;
        self->hit[4].bone = 3;
        break;
    case 5:
        self->hit[0].bone = 0;
        self->hit[1].bone = 1;
        self->hit[2].bone = 1;
        self->hit[3].bone = 1;
        self->hit[4].bone = 0;
        self->hit[5].bone = 1;
        break;
    }
}
