/* FUN_0021e658 (SpellShapeShift): encerra a magia 6 quadros depois do inicio. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[4];
    s32 f3E4;               /* 0x3E4 */
    char p3E8[0xC];
    s32 f3F4;               /* 0x3F4 */
    s32 f3F8;               /* 0x3F8 */
} Actor;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct SpellShapeShift {
    char p00[8];
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C */
    char p20[0xC];
    VE *vt;                 /* 0x2C */
    s8 kind;                /* 0x30 */
    char p31[3];
    s32 f34;                /* 0x34 */
} SpellShapeShift;
typedef SpellShapeShift Self;

extern s32 D_003F736C;

void SpellShapeShift_v4(Self *self, BYREF_PARAM(V3, pos))
{ BYREF_LOCAL(V3, pos)
    if (self->t0 + 6 < D_003F736C)
        ((void (*)(void *))self->vt[2].f)((char *)self + self->vt[2].d);
}
