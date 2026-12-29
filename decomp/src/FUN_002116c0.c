/* FUN_002116c0: destrutor da SpellLassoCapture (g++ 2.95).
   Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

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

extern VE D_003B9848[];
extern void list_free_all(Handle *);
extern void FUN_00196ee8(Rope *, s32);
extern void Spell_destroy(SpellLassoCapture *, s32);
extern void FUN_0017b3b0(void *);

static inline void set_4a0(Actor *o, s32 v)
{
    if (o->f4A0 != v)
        o->f4A0 = v;
}

void SpellLassoCapture_destroy(SpellLassoCapture *self, s32 flags)
{
    self->vt = D_003B9848;
    set_4a0(self->o, self->f4C);
    list_free_all(&self->target);
    FUN_00196ee8(&self->c, 2);
    FUN_00196ee8(&self->b, 2);
    FUN_00196ee8(&self->a, 2);
    Spell_destroy(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
