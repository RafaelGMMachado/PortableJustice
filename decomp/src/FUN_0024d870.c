/* FUN_0024d870: SpellSGFlyingStrike, aplica o dano do golpe num alvo, multiplicado por k; as vezes derruba
   (flag 0x800, chance lida da tabela). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Info { char p0[0x48]; u8 kind; } Info;
typedef struct Sheet { char p0[0x308]; Info info; } Sheet;

typedef struct FlyingStrike {
    char p0[4];
    u32 seed;           /* 0x04 */
    s32 level;          /* 0x08 */
    Sheet *sheet;       /* 0x0C */
    char p10[0x30 - 0x10];
    void *o;            /* 0x30 */
} FlyingStrike;

typedef struct CheatLevel { s32 n; } CheatLevel;

extern CheatLevel D_003F7F60;
extern char *D_003A9DE8[];
extern char D_003D8E50[], D_003F89A8[], D_003E0F60[], D_003E0CE0[];

extern s64 actor_get_flags(void *);
extern f32 FUN_0019f790(FlyingStrike *);
extern f32 FUN_001ac028(u8, u8, char *, char *, char *);
extern s32 FUN_001acb98(void *, char *);
extern void FUN_001acd30(void *, void *, void *);
extern double lib_fptodp(f32); /* float -> double (biblioteca) */
extern void debug_print(s32, char *, ...);
extern s32 FUN_00163408(f32, f32, void *, void *, u32, s32, f32 *, s32 *, V3 *);

static inline f32 frand(FlyingStrike *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(self->seed >> 16) * (1.0f / 65536.0f);
}

/* o nivel forcado por D_003F7F60 (1..5) vence o do objeto */
static inline s32 get_level(FlyingStrike *self)
{
    s32 n = self->level;
    return (u32)(D_003F7F60.n - 1) > 4 ? n : D_003F7F60.n;
}

static inline f32 power_value(Info *info, char *stat, char *table)
{
    return FUN_001ac028(0, info->kind, info->p0, stat, table);
}

#define POWER(self, stat) power_value(&(self)->sheet->info, stat, D_003A9DE8[(u8)get_level(self)])

void FUN_0024d870(FlyingStrike *self, void *target, f32 k)
{
    char *name;
    f32 base;
    f32 dmg;
    f32 extra;
    f32 chance;
    u32 flags;

    if (actor_get_flags(target) & 0x800000)
        return;
    if (actor_get_flags(target) & 0x40000000)
        return;
    base = FUN_0019f790(self);
    extra = POWER(self, D_003D8E50);
    dmg = base + frand(self) * extra;
    name = D_003E0F60;
    flags = FUN_001acb98(self->o, name) ? 0x20010501 : 0x20010401;
    FUN_001acd30(target, self->o, name);
    dmg *= k;
    chance = frand(self);
    if (chance < POWER(self, D_003F89A8))
        flags |= 0x800;
    debug_print(0x40, D_003E0CE0, lib_fptodp(dmg), lib_fptodp(k));
    FUN_00163408(dmg, dmg, target, self->o, flags, 0, 0, 0, 0);
}
