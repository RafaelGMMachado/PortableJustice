/* FUN_002120c0 (SpellLassoCapture): quadro da magia; conta o tempo e chama o estado atual.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V2 { f32 x, y; } V2;
typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0xC0];
    s32 f4A0;               /* 0x4A0 */
    char p4A4[0x30];
    s32 f4D4;               /* 0x4D4 */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct Handle { Actor *p; } Handle;

typedef struct Rope {
    char p00[8];
    f32 len;                /* 0x08 */
    char p0C[0xC];
    V3 end;                 /* 0x18 */
    char p24[0x5C];
} Rope;

typedef struct SpellLassoCapture {
    char p00[8];
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    s32 state;              /* 0x30 */
    s32 t;                  /* 0x34 */
    s32 tMax;               /* 0x38 */
    V3 tip;                 /* 0x3C */
    char p48[4];
    s32 f4C;                /* 0x4C */
    Rope a;                 /* 0x050 */
    Rope b;                 /* 0x0D0 */
    Rope c;                 /* 0x150 */
    Handle target;          /* 0x1D0 */
} SpellLassoCapture;

extern void FUN_00212158(SpellLassoCapture *);
extern void FUN_00212618(SpellLassoCapture *);
extern void FUN_00212850(SpellLassoCapture *);

void SpellLassoCapture_v4(SpellLassoCapture *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    self->t++;
    switch (self->state) {
    case 0:
        FUN_00212158(self);
        break;
    case 1:
        FUN_00212618(self);
        break;
    case 2:
        FUN_00212850(self);
        break;
    }
}
