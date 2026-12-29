/* SpellBlowBackBreath: aplica o dano do sopro num alvo, com sorteio do efeito extra (bit 18).
 * Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Mat34 { f32 m[12]; } Mat34;

/* Objeto preso ao dono (carona, corda...): só o empurrão interessa aqui. */
typedef struct Ctrl {
    char p000[0x300];
    Mat34 mat;              /* 0x300 */
    char p330[0x60];
    V3 push;                /* 0x390 */
} Ctrl;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 yaw;                /* 0x004 */
    char p006[0x26];
    s32 id;                 /* 0x02C */
    char p030[0x78];
    char pool[4];           /* 0x0A8 */
    s8 fAC;                 /* 0x0AC */
    char p0AD[0x1B3];
    void **names;           /* 0x260 */
    char p264[0x178];
    s32 x3DC;               /* 0x3DC */
    char p3E0[0xBC];
    Ctrl *ctrl;             /* 0x49C */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Sheet {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Sheet;

typedef struct Breath {
    char p00[4];
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Sheet *sheet;           /* 0x0C */
    Actor *owner;           /* 0x10 */
    char p14[0x18];
    VE *vt;                 /* 0x2C */
    Actor *actor;           /* 0x30 */
    V3 org;                 /* 0x34 */
    f32 len;                /* 0x40 */
    f32 reach;              /* 0x44 */
    V3 axis;                /* 0x48 */
    V3 side;                /* 0x54 */
    V3 side2;               /* 0x60 */
    V3 up;                  /* 0x6C */
    s32 tStart;             /* 0x78 */
    s32 tAnim;              /* 0x7C */
    s32 tEnd;               /* 0x80 */
    s32 snd;                /* 0x84 */
} Breath;

extern s32 D_003F736C;
extern s32 D_003F7F60;
extern s32 D_003A9DE8[];
extern char D_003D8E50[], D_003D8E90[], D_003DAAF8[];

extern s64 actor_get_flags(Actor *);
extern f32 FUN_0019f790(Breath *);
extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern void debug_print(s32, char *, ...);
extern void FUN_001acd30(Actor *, Actor *, char *);
#ifdef __mips__
extern s32 FUN_00163408(Actor *, Actor *, f32, f32, u32, s32, f32 *, s32 *, V3 *);
#else
extern s32 FUN_00163408(f32, f32, Actor *, Actor *, u32, s32, f32 *, s32 *, V3 *);
#endif

/* sorteio de 0 a 1 com a semente do próprio poder */
static inline f32 frand(Breath *self)
{
    self->seed = self->seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(self->seed >> 16) * (1.0f / 65536.0f);
}

/* Nível do poder: o global de teste vale só de 1 a 5. */
static inline s32 level_of(s32 l)
{
    if (D_003F7F60 >= 1 && D_003F7F60 <= 5)
        return D_003F7F60;
    return l;
}

/* Valor do poder no nível atual. */
static inline f32 power(Breath *self, char *name)
{
    Info *i = &self->sheet->info;

    return FUN_001ac028(0, i->kind, i, name, D_003A9DE8[(u8)level_of(self->level)]);
}

void SpellBlowBackBreath_v8(Breath *self, s32 what, Actor *target)
{
    s32 kind = 0x10080;

    if (target && !(actor_get_flags(target) & 0x100000)) {
        f32 lo = FUN_0019f790(self);
        f32 hi = lo + power(self, D_003D8E50);
        f32 chance = power(self, D_003D8E90);

        if (frand(self) < chance) {
            debug_print(0x800000, D_003DAAF8, target->id, target, D_003F736C);
            kind = 0x50080;
        }
        FUN_001acd30(target, self->actor, self->sheet->name);
#ifdef __mips__
        FUN_00163408(target, self->actor, lo, hi, kind, 0, 0, 0, 0);
#else
        FUN_00163408(lo, hi, target, self->actor, kind, 0, 0, 0, 0);
#endif
    }
}
