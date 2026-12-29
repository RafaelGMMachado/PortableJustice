/* FUN_0020ed20: construtor da SpellFlyingCharge (base FUN_0019f2c8).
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

typedef struct SpellFlyingCharge {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C */
    s32 t1;                 /* 0x20 */
    char p24[8];
    void *vt;               /* 0x2C */
    s32 first;              /* 0x30 */
    V3 dir;                 /* 0x34 */
    s16 f40;                /* 0x40 */
    s16 f42;                /* 0x42 */
    s32 sysA;               /* 0x44 */
    s32 sysB;               /* 0x48 */
    V3 handA;               /* 0x4C */
    V3 handB;               /* 0x58 */
    s32 tStart;             /* 0x64 */
    s32 snd;                /* 0x68 */
} SpellFlyingCharge;

asm(".extern D_003F8B9C, 4");

extern char D_003B97B0[], D_003DC1E0[], D_003DC238[], D_003DC200[];
extern struct { s32 n; } D_003F736C;
extern char *D_003F8B9C;

extern void Spell_construct(SpellFlyingCharge *, s32, Actor *, s32, s32);
extern void *lump_get_entry(void *, char *, s32);
extern void debug_print(s32, char *, ...);
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001085f8(void *);
extern void FUN_00210538(SpellFlyingCharge *);
extern s32 FUN_001a43f8(void *, Actor *, f32);

static inline void v3_zero(V3 *v) { v->x = 0; v->y = 0; v->z = 0; }

SpellFlyingCharge *SpellFlyingCharge_construct(SpellFlyingCharge *self, s16 ang, s32 a2, s32 a3, Actor *o, s32 a5)
{
    char *name;
    void *r;

    Spell_construct(self, a3, o, a5, 1);
    self->vt = D_003B97B0;
    v3_zero(&self->dir);
    v3_zero(&self->handA);
    v3_zero(&self->handB);
    self->f40 = ang;
    self->snd = -1;
    self->f42 = ang;
    self->first = 1;
    self->f18 = 7;
    self->sysA = 0;
    self->sysB = 0;
    self->t1 = D_003F736C.n + 120;
    if (self->o->f3DC) {
        name = D_003DC1E0;
        r = lump_get_entry(*self->o->names, name, 1);
    } else {
        name = D_003DC238;
        r = lump_get_entry(*self->o->names, name, 1);
    }
    if (!r) {
        debug_print(0x800, D_003DC200, name);
    } else {
        FUN_00106a88(0.5f, self->o->pool, r, 0x806);
        {
            s32 t = self->t0;

            self->tStart = t + FUN_001085f8(r);
        }
        FUN_00210538(self);
        FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8B9C, 1), self->o, 1.0f);
    }
    return self;
}
