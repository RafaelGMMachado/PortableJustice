/* FUN_0021d5c8 (SpellPhaseEvade): particulas no corpo do dono, com tamanho que sobe e desce com o tempo.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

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
typedef struct SpellPhaseEvade {
    char p00[8];
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C */
    s32 t1;                 /* 0x20 */
    char p24[4];
    s32 f28;                /* 0x28 */
    void *vt;               /* 0x2C */
    s32 snd;                /* 0x30 */
    s32 old3F4;             /* 0x34 */
    s32 count;              /* 0x38 */
} SpellPhaseEvade;
typedef SpellPhaseEvade Self;

extern s32 D_003F736C;
extern void FUN_001f5868(Actor *, s32, u32, void *, V3 *, f32);

void SpellPhaseEvade_v5(Self *self)
{
    f32 k = (f32)(D_003F736C - self->t0) / (f32)(self->t1 - self->t0);

    if (k > 2.0f)
        k = 0.0f;
    else if (k > 1.0f)
        k = 2.0f - k;
    FUN_001f5868(self->o, 0, 0xDE7E0D0E, 0, 0, k * 10000.0f + 7000.0f);
}
