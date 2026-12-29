/* FUN_002139e0 (SpellLassoSpin): quadro da magia; conta o tempo, chama o estado e encerra o giro depois de 60 quadros.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Part { V3 pos; V3 vel; } Part;
/* corda (curva de particulas) */
typedef struct Rope {
    s32 n;                  /* 0x00 */
    char p04[4];
    f32 len;                /* 0x08 */
    char p0C[8];
    struct Part *parts;     /* 0x14 */
    V3 end;                 /* 0x18 */
    char p24[0x38];
    f32 tail;               /* 0x5C */
    char p60[0x20];
} Rope;
typedef struct Ref { char p00[0xC]; struct Actor *obj; } Ref;
typedef struct Handle { Ref *p; } Handle;
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x10C];       /* 0x0A8 */
    Ref *lock;              /* 0x1B4 */
    char p1B8[0xA8];
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0xC0];
    struct Rope *f4A0;      /* 0x4A0 */
    char p4A4[0x30];
    s32 f4D4;               /* 0x4D4 */
    char p4D8[0x220];
    char f6F8[4];           /* 0x6F8 */
} Actor;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct SpellLassoSpin {
    char p00[8];
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x14];
    s32 f28;                /* 0x28 */
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 t;                  /* 0x34 */
    s32 tMax;               /* 0x38 */
    V3 tip;                 /* 0x3C */
    char p48[4];
    f32 dist;               /* 0x4C */
    s32 speed;              /* 0x50 */
    s32 phase;              /* 0x54 */
    s32 yaw;                /* 0x58 */
    s32 sound;              /* 0x5C */
    Rope *held;             /* 0x60 */
    Rope a;                 /* 0x064 */
    Rope b;                 /* 0x0E4 */
    Rope c;                 /* 0x164 */
    Handle target;          /* 0x1E4 */
} SpellLassoSpin;
typedef SpellLassoSpin Self;
typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 FUN_0019f428(Self *, s32);
/* metodo 2 da propria magia: encerra */
#define spell_end(s) ((void (*)(void *))(s)->vt[2].f)((char *)(s) + (s)->vt[2].d)
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

extern s32 D_003F736C;
extern void FUN_00213ad0(Self *);
extern void FUN_002141d8(Self *);
extern void FUN_00214658(Self *);

void SpellLassoSpin_v4(Self *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    self->t++;
    switch (self->state) {
    case 0:
        FUN_00213ad0(self);
        break;
    case 1:
        FUN_002141d8(self);
        break;
    case 2:
        FUN_00214658(self);
        if (self->t >= 60) {
            if (self->t == 60)
                self->f28 = D_003F736C;
            if (!FUN_0019f428(self, 0))
                spell_end(self);
        }
        break;
    }
}
