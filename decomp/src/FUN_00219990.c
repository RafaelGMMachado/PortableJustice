/* FUN_00219990 (SpellThrowTiara): construtor; escolhe o alvo a frente.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8C34, 4");
asm(".extern D_003F8C38, 4");
#include "../include/common.h"
#include "../include/target_mask.h"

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
typedef struct SpellThrowTiara {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[0xC];
    s32 endAt;              /* 0x20 */
    char p24[8];
    VE *vt;                 /* 0x2C */
    s32 throwAt;            /* 0x30 */
    s32 done;               /* 0x34 */
    Handle target;          /* 0x38 */
} SpellThrowTiara;
typedef SpellThrowTiara Self;
typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern char D_003F8978[];
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern void handle_set(Handle *, Actor *);
#ifdef __mips__
extern Actor *FUN_001f4d80(Actor *, f32, f32, f32, s32, s32, s64, s32);
#else
extern Actor *FUN_001f4d80(Actor *, s32, s32, TargetMask, s32, f32, f32, f32);
#endif
extern void Spell_construct(Self *, s32, Actor *, Def *, s32);
extern void debug_print(s32, char *, ...);
#ifdef __mips__
extern s32 FUN_001f4ba0(Actor *, f32, char *, char *, s32, s32, void **);
#else
extern s32 FUN_001f4ba0(Actor *, char *, char *, s32, s32, void **, f32);
#endif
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
/* cone por endereco: o 70.0 fica num registrador, como no original */
static inline Actor *pick(Actor *o, f32 r, f32 cone, s64 mask)
{
    f32 *p = &cone;

#ifdef __mips__
    return FUN_001f4d80(o, 6.0f, r, *p, 0, 0, mask, 0);
#else
    return FUN_001f4d80(o, 0, 0, mask, 0, 6.0f, r, *p);
#endif
}
static inline Actor *aim(Self *self, s64 mask)
{
    Actor *o = self->o;

    return pick(o, stat(self, D_003F8978) * 12.0f, 70.0f, mask);
}

extern VE D_003B9C18[];
extern struct { s32 n; } D_003F736C;
extern char D_003DCA40[], D_003DCB58[], D_003DCB48[], D_003F8970[], D_003F89A8[];
extern struct { f32 v; } D_003F8C34, D_003F8C38;

Self *SpellThrowTiara_construct(Self *self, s32 a1, s32 a2, s32 lvl, Actor *o, Def *def)
{
    Handle *h = &self->target;
    Actor *t;

    Spell_construct(self, lvl, o, def, 1);
    self->vt = D_003B9C18;
    self->throwAt = D_003F736C.n + 21;
    self->done = 0;
    self->target.p = 0;
    handle_set(h, 0);
    debug_print(0x40, D_003DCA40, D_003F736C.n);
#ifdef __mips__
    self->endAt = D_003F736C.n + FUN_001f4ba0(self->o, 0.05f, D_003DCB58, D_003DCB48, 0, 0x802, 0);
#else
    self->endAt = D_003F736C.n + FUN_001f4ba0(self->o, D_003DCB58, D_003DCB48, 0, 0x802, 0, 0.05f);
#endif
    if ((t = aim(self, (s64)0x8000 << 21))
        || (t = aim(self, (s64)0x8000 << 18)))
        handle_set(h, t);
    D_003F8C34.v = stat(self, D_003F8970);
    D_003F8C38.v = stat(self, D_003F89A8);
    return self;
}
