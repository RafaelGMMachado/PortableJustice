/* FUN_0021e478 (SpellShapeShift): construtor; poe no dono o efeito de mudanca de forma. Nomes sao hipoteses. */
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

extern VE D_003B9FA8[];
extern char D_003D8ED0[], D_003F8970[], D_003F8C90[], D_003DD178[];
extern void Spell_construct(Self *, s32, Actor *, Def *, s32);
extern f32 FUN_0019f790(Self *);
extern f32 FUN_0019f848(Self *);
extern s32 FUN_001eaa80(Actor *, char *, char *, f32, f32, f32, f32);

Self *SpellShapeShift_construct(Self *self, s32 a1, s32 a2, s32 lvl, Actor *o, Def *def)
{
    Spell_construct(self, lvl, o, def, 1);
    self->vt = D_003B9FA8;
    self->kind = lvl - 1;
    self->f34 = 0;
    self->f18 = 0;
    FUN_001eaa80(o, D_003F8C90, D_003DD178, stat(self, D_003D8ED0), FUN_0019f790(self), FUN_0019f848(self),
                 stat(self, D_003F8970));
    return self;
}
