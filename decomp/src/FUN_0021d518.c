/* FUN_0021d518 (SpellPhaseEvade): destrutor. Nomes sao hipoteses. */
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
static inline void *vp(Actor *o, s32 off) { VE *e = VENT(o, off); return ((void *(*)(void *))e->f)((char *)o + e->d); }
static inline s32 vi(Actor *o, s32 off) { VE *e = VENT(o, off); return ((s32 (*)(void *))e->f)((char *)o + e->d); }
static inline void vsetf(Actor *o, s32 off, f32 v) { VE *e = VENT(o, off); ((void (*)(void *, f32))e->f)((char *)o + e->d, v); }
static inline void vseti(Actor *o, s32 off, u32 v) { VE *e = VENT(o, off); ((void (*)(void *, u32))e->f)((char *)o + e->d, v); }

extern char D_003B9E78[];
extern void FUN_001a4038(s32);
extern void Spell_destroy(Self *, s32);
extern void FUN_0017b3b0(void *);

void SpellPhaseEvade_destroy(Self *self, s32 flags)
{
    self->vt = D_003B9E78;
    vsetf(vp(self->o, 0x150), 0x70, 1.0f);
    self->o->f3E4 = 0;
    self->o->f3F8 = 0;
    FUN_001a4038(self->snd);
    self->o->f3F4 = self->old3F4;
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
