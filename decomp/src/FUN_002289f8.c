/* FUN_002289f8 (SpellSpeedBoost): aplica o efeito de velocidade no dono e encerra a magia.
   Nomes sao hipoteses. */
#include "../include/common.h"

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
typedef struct Timer { u8 state; char p01[3]; s32 f4, f8, fC; char *name; void *vt; } Timer;
typedef struct SpellSpeedBoost {
    char p00[8];
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    char p14[4];
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    VE *vt;                 /* 0x2C */
    Timer timer;            /* 0x30 */
} SpellSpeedBoost;
typedef SpellSpeedBoost Self;
typedef struct CheatLevel { s32 n; } CheatLevel;
extern CheatLevel D_003F7F60;
extern s32 D_003A9DE8[];
extern f32 FUN_001ac028(s32, s32, Info *, void *, s32);
extern s32 FUN_001f5ef0(Timer *, s32, char *, s32);
/* metodo 2 da propria magia: encerra */
#define spell_end(s) ((void (*)(void *))(s)->vt[2].f)((char *)(s) + (s)->vt[2].d)
static inline f32 fmax_s(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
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
static inline f32 stat(Self *self, void *tbl)
{
    Info *info = &self->def->info;

    return FUN_001ac028(0, info->kind, info, tbl, D_003A9DE8[(u8)level(self)]);
}

extern char D_003D8ED0[], D_003F8970[], D_003D8E30[], D_003D8E80[], D_003DDD40[], D_003F8D70[];
extern s32 FUN_001e6940(Actor *, Def *, s32, s32, f32, f32, s32, char *, f32);

void FUN_002289f8(Self *self)
{
    s32 time = (s32)(stat(self, D_003D8ED0) * 60.0f);
    f32 speed = stat(self, D_003F8970);
    f32 anim = fmax_s(1.75f, stat(self, D_003D8E30));

    {
        Actor *o = self->o;
        Def *def = self->def;

        FUN_001e6940(o, def, (u8)level(self), time, speed, anim, 0, D_003DDD40, stat(self, D_003D8E80));
    }
    FUN_001f5ef0(&self->timer, 3, D_003F8D70, 999999);
    spell_end(self);
}
