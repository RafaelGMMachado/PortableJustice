/* FUN_00216300 (SpellLassoYank): toca a animacao de puxar e prende (ou recolhe) a corda.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8BEC, 4");
asm(".extern D_003F8BF8, 4");
asm(".extern D_003F8C04, 4");
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;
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
typedef struct SpellLassoYank {
    char p00[4];
    u32 seed;               /* 0x04 */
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
    Rope *held;             /* 0x4C */
    Rope a;                 /* 0x050 */
    Rope b;                 /* 0x0D0 */
    Rope c;                 /* 0x150 */
    Handle target;          /* 0x1D0 */
} SpellLassoYank;
typedef SpellLassoYank Self;
typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern void FUN_00197608(Rope *, s32, V2 *, f32);
extern void FUN_00197400(Rope *);
extern void FUN_00196f30(Rope *, s32);
extern void FUN_001977c8(Rope *, f32);
extern Actor *handle_target(Handle *);
extern void *lump_get_entry(void *, char *, s32);
extern void FUN_00106a88(f32, void *, void *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
static inline f32 o_rad(Actor *o) { VE *e = VENT(o, 0x28); return ((f32 (*)(void *))e->f)((char *)o + e->d); }
static inline s32 iround(f32 x) { return (s32)(x + 0.5f); }
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}

extern char *D_003F8BEC, *D_003F8BF8, *D_003F8C04;

void FUN_00216300(Self *self)
{
    V2 d;

    if (self->t == iround(self->tMax * 0.5f) && self->target.p) {
        Actor *o = self->o;

        void *anim = lump_get_entry(*o->names, o->f3DC ? D_003F8BF8 : D_003F8BEC, 1);

        FUN_00106a88(0.1f, self->o->pool, anim, 0x806);
    }
    if (self->t >= self->tMax) {
        Rope *c;

        if (self->target.p) {
            Rope *a = &self->a;

            FUN_00196f30(a, 20);
            FUN_001977c8(a, 0.05f);
            FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8C04, 1), self->o, 1.0f);
        } else {
            FUN_00197400(&self->a);
        }
        c = &self->c;
        {
            f32 k = o_rad(handle_target(&self->target));

            d.x = 1.0f;
            d.y = 0.0f;
            FUN_00197608(c, 4, &d, k * 0.5f);
        }
        self->t = 0;
        self->tMax = 16;
        self->state = 2;
    }
}
