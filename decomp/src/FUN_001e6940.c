/* FUN_001e6940: poe no ator o efeito de velocidade; se ja existe, so renova o tempo.
   Nomes sao hipoteses. */
#include "../include/function_names.h"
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
/* lista de efeitos do ator: busca pelo tipo e inclui */
typedef struct Effect { char p00[8]; VE *vt; s32 fC, f10, f14, f18, f1C, f20, f24; } Effect;
#define VENT(v, off) ((VE *)((char *)(v)->vt + (off)))
static inline Actor *o_fx(Actor *o) { VE *e = VENT(o, 0x150); return ((Actor *(*)(void *))e->f)((char *)o + e->d); }
extern void *Power_BuffSpeedBurst_type(void);
extern void *FUN_0017b380(s32);

extern Effect *Power_BuffSpeedBurst_construct(void *, Actor *, Def *, s32, s32, f32, f32, s32, char *, f32);

static inline Effect *fx_get(Actor *l)
{
    VE *e = VENT(l, 0x20);
    char *t = (char *)l + e->d;

    return ((Effect *(*)(void *, void *))e->f)(t, Power_BuffSpeedBurst_type());
}

static inline s32 fx_add(Actor *l, Effect *x)
{
    VE *e = VENT(l, 0x10);

    return ((s32 (*)(void *, Effect *))e->f)((char *)l + e->d, x);
}

s32 FUN_001e6940(Actor *self, Def *def, u8 lvl, s32 time, f32 speed, f32 anim, s32 mode, char *name, f32 dmg)
{
    Effect *x = fx_get(o_fx(self));

    if (!x) {
        x = Power_BuffSpeedBurst_construct(FUN_0017b380(0x4C), self, def, lvl, time, speed, anim, mode, name, dmg);
        if (fx_add(o_fx(self), x))
            return 1;
        if (x)
            ((void (*)(void *, s32))VENT(x, 0xA8)->f)((char *)x + VENT(x, 0xA8)->d, 3);
        return 0;
    }
    x->f20 = 0;
    x->f24 += time;
    return 1;
}
