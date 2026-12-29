/* FUN_00226490: construtor de SpellTimestop (base FUN_0019f2c8): inicia a animacao, cria o efeito do tempo parado com a
 * duracao do nivel e toca os dois sons. Nomes sao hipoteses. */
#include "../include/function_names.h"
asm(".extern D_003F8D30, 4");
asm(".extern D_003F8D34, 4");
asm(".extern D_003F8D38, 4");
asm(".extern D_003F8D3C, 4");
#include "../include/common.h"

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;
typedef struct Pool {
    char p00[6];
    u16 flags;              /* 0x06 */
} Pool;
typedef struct Owner {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0xA2];
    Pool pool;              /* 0x0A8 */
    char p0B0[0x1B0];
    char **names;           /* 0x260 */
    char p264[0x104];
    s32 f368;               /* 0x368 */
    char p36C[0x70];
    s32 f3DC;               /* 0x3DC */
    s32 f3E0;               /* 0x3E0 */
    s32 f3E4;               /* 0x3E4 */
    char p3E8[0x10];
    s32 f3F8;               /* 0x3F8 */
} Owner;
typedef struct Info { char p00[0x48]; u8 kind; } Info;
typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;
typedef struct SpellTimestop {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Owner *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    s32 t0;                 /* 0x1C: quadro inicial */
    s32 endAt;              /* 0x20: quadro final */
    char p24[8];
    VE *vt;                 /* 0x2C */
    s32 t;                  /* 0x30 */
    s32 tMax;               /* 0x34 */
} SpellTimestop;
typedef SpellTimestop Self;
typedef struct CheatLevel { s32 n; } CheatLevel;

extern char D_003BA4A8[], D_003F8970[], D_003D8ED0[];
typedef struct StrRef { char *p; } StrRef;
extern StrRef D_003F8D30, D_003F8D34, D_003F8D38, D_003F8D3C;
extern s32 FUN_001f1048(void *, s32, s32, f32);

extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern void *lump_get_entry(void *, char *, s32);
extern void Spell_construct(Self *, s32, Owner *, Def *, s32);
extern s32 FUN_001a43f8(void *, void *, f32);
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);

static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a > b ? a : b;
#endif
    return r;
}
/* Nivel da magia: o global de teste vale so de 1 a 5. */
static inline s32 level(Self *self)
{
    s32 l = self->level;

    if (D_003F7F60.n >= 1 && D_003F7F60.n <= 5)
        return D_003F7F60.n;
    return l;
}
/* Valor da magia no nivel atual. */
static inline f32 stat(Self *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

SpellTimestop *SpellTimestop_construct(SpellTimestop *self, s32 a1, s32 a2, s32 lv, Owner *owner, Def *def)
{
    void *snd1;
    void *snd2;
    f32 k;
    s32 n;

    Spell_construct(self, lv, owner, def, 1);
    self->t = 0;
    self->vt = (VE *)D_003BA4A8;
    self->tMax = FUN_001f4ba0(self->o, D_003F8D34.p, D_003F8D30.p, 0, 0x802, 0, 0.05f);
    self->f18 = 3;
    k = fmax_s(0.0f, stat(self, D_003F8970));
    n = level(self);
    {
        Owner *o = self->o;

        FUN_001f1048(o, n, (s32)(stat(self, D_003D8ED0) * 60.0f), k);
    }
    snd1 = lump_get_entry(self->o->names[0], D_003F8D3C.p, 1);
    snd2 = lump_get_entry(self->o->names[0], D_003F8D38.p, 1);
    FUN_001a43f8(snd1, self->o, 1.0f);
    FUN_001a43f8(snd2, self->o, 1.0f);
    return self;
}
