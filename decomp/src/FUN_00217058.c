/* FUN_00217058: construtor da SpellPowerKick (base FUN_0019f2c8). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8C10, 4");

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    char p004[0xA4];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x178];
    s32 f3DC;               /* 0x3DC */
    char p3E0[0x318];
    char action[4];         /* 0x6F8 */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

typedef struct SpellPowerKick {
    char p00[8];
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    void *vt;               /* 0x2C */
    s32 state;              /* 0x30 */
    s32 tEnd;               /* 0x34 */
    s32 ev;                 /* 0x38 */
    s32 snd;                /* 0x3C */
    void *anim;             /* 0x40 */
} SpellPowerKick;

extern char D_003B9A10[], D_003DC830[], D_003DC818[];
extern s32 D_003F736C;
extern char *D_003F8C10;

extern void Spell_construct(SpellPowerKick *, s32, Actor *, s32, s32);
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
extern s32 FUN_00108660(void *, s32, f32);
extern void FUN_00217168(SpellPowerKick *, s32);
extern void *lump_get_entry(void *, char *, s32);
extern s32 FUN_001a43f8(void *, Actor *, f32);

SpellPowerKick *SpellPowerKick_construct(SpellPowerKick *self, s32 a1, s32 a2, s32 a3, Actor *o, s32 a5)
{
    Spell_construct(self, a3, o, a5, 1);
    self->vt = D_003B9A10;
    self->state = 0;
    self->ev = 0;
    self->snd = -1;
    self->anim = 0;
    self->tEnd = D_003F736C + FUN_001f4ba0(self->o, D_003DC830, D_003DC818, 1, 0x802, &self->anim, 0.05f);
    self->ev = FUN_00108660(self->anim, 3, o->f3DC ? 0.3f : 0.25f);
    FUN_00217168(self, 0);
    FUN_001a43f8(lump_get_entry(*self->o->names, D_003F8C10, 1), self->o, 1.0f);
    self->f18 = 7;
    return self;
}
