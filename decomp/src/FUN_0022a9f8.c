/* SpellWhirlwind: atualizacao por quadro, conforme o estado. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;
typedef struct Info { char pad0[0x48]; u8 kind; } Info;
typedef struct Hero {
    char pad0[0x100];
    char data[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Hero;
typedef struct Owner {
    VEnt *vt;
    char pad4[0x260 - 4];
    char **mgr;             /* 0x260 */
    char pad264[0x368 - 0x264];
    s32 player;             /* 0x368 */
    char pad36C[0x3DC - 0x36C];
    s32 alt;                /* 0x3DC */
} Owner;

/* SpellWhirlwind (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Whirl {
    s32 x0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Hero *hero;             /* 0x0C */
    Owner *owner;           /* 0x10 */
    f32 x14;
    s32 x18;
    char pad1C[0x2C - 0x1C];
    void *vt;               /* 0x2C */
    f32 x30, x34;
    f32 maxHealth;          /* 0x38 */
    f32 radius;             /* 0x3C */
    f32 x40, x44, x48, x4C, x50;
    s32 x54, x58, x5C, x60;
    f32 x64;
    s32 state;              /* 0x68 */
    s32 timer;              /* 0x6C */
    s32 limit;              /* 0x70 */
    s32 sound;              /* 0x74 */
    f32 power;              /* 0x78 */
    s32 x7C, x80, pad84;
    s64 flags[32];          /* 0x088 */
    Handle target[32];      /* 0x188 */
    s32 beam[3];            /* 0x208 */
    s32 active;             /* 0x214 */
} Whirl;

extern void FUN_0022cb38(Whirl *);
extern void FUN_0022aab0(Whirl *);
extern void FUN_0022abf0(Whirl *);
extern void FUN_0022ae70(Whirl *);

void SpellWhirlwind_v4(Whirl *self, BYREF_PARAM(V3, v))
{ BYREF_LOCAL(V3, v)
    self->timer++;
    if (self->active)
        FUN_0022cb38(self);
    switch (self->state) {
    case 0:
        FUN_0022aab0(self);
        break;
    case 1:
        FUN_0022abf0(self);
        break;
    case 2:
        FUN_0022ae70(self);
        break;
    }
}
