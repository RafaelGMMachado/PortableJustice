/* FUN_0021d348 (SpellPhaseEvade): construtor. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F8C70, 4");
asm(".extern D_003F8C74, 4");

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
typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}
static inline f32 stat(Self *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

extern char D_003B9E78[], D_003DCFA8[], D_003F8970[];
extern char *D_003F8C70, *D_003F8C74;
extern s32 D_003F736C;
extern void Spell_construct(Self *, s32, Actor *, Def *, s32);
extern void *lump_get_entry(void *, char *, s32);
extern void FUN_00106938(void *, void *, s32, f32, f32);
extern s32 FUN_001085f8(void *);
extern void FUN_001a4640(void *, V3 *, f32);

Self *SpellPhaseEvade_construct(Self *self, s32 a1, s32 a2, s32 lvl, Actor *o, Def *def)
{
    V3 pos;
    void *a;

    Spell_construct(self, lvl, o, def, 1);
    self->vt = D_003B9E78;
    self->snd = -1;
    self->f18 = 3;
    a = lump_get_entry(*self->o->names, self->o->f3DC ? D_003F8C74 : D_003F8C70, 1);
    FUN_00106938(self->o->pool, a, 0x800, 0.2f, 0.2f);
    self->t1 = D_003F736C + FUN_001085f8(a);
    {
        void *s = lump_get_entry(*self->o->names, D_003DCFA8, 1);

        pos = *(V3 *)vp(self->o, 8);
        FUN_001a4640(s, &pos, 1.0f);
    }
    self->old3F4 = o->f3F4;
    o->f3F4 = 1;
    {
        Actor *m = vp(self->o, 0x150);
        VE *e = VENT(m, 0x70);
        char *t = (char *)m + e->d;

        ((void (*)(void *, f32))e->f)(t, stat(self, D_003F8970));
    }
    self->count = 0;
    return self;
}
