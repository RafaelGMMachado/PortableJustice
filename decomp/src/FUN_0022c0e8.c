/* SpellWhirlwind: a cada 20 quadros fere os alvos presos e procura outros. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;
typedef struct Info { char pad0[0x48]; u8 kind; } Info;
typedef struct Hero {
    char pad0[0x100];
    char data[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Hero;
typedef struct Owner {
    VEnt *vt;
    char pad4[0x260 - 4];
    char **mgr;             /* 0x260 */
    char pad264[0x368 - 0x264];
    s32 player;             /* 0x368 */
    char pad36C[0x3DC - 0x36C];
    s32 alt;                /* 0x3DC */
} Owner;

/* SpellWhirlwind (nome do RTTI); os nomes dos campos sao hipoteses. */
typedef struct Whirl {
    s32 x0;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Hero *hero;             /* 0x0C */
    Owner *owner;           /* 0x10 */
    f32 x14;
    s32 x18;
    char pad1C[0x2C - 0x1C];
    void *vt;               /* 0x2C */
    f32 x30, x34;
    f32 maxHealth;          /* 0x38 */
    f32 radius;             /* 0x3C */
    f32 x40, x44, x48, x4C, x50;
    s32 x54, x58, x5C, x60;
    f32 x64;
    s32 state;              /* 0x68 */
    s32 timer;              /* 0x6C */
    s32 limit;              /* 0x70 */
    s32 sound;              /* 0x74 */
    f32 power;              /* 0x78 */
    s32 x7C, x80, pad84;
    s64 flags[32];          /* 0x088 */
    Handle target[32];      /* 0x188 */
    s32 beam[3];            /* 0x208 */
    s32 active;             /* 0x214 */
} Whirl;

typedef struct Clock { s32 t; } Clock;
extern Clock D_003F736C;
extern s32 D_003F7F60;
extern s32 D_003A9DE8[];
extern char D_003D8E50[];
extern void FUN_0022c738(Whirl *);
extern void FUN_0022c2c8(Whirl *);
extern f32 FUN_0019f790(Whirl *);
extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern s64 actor_get_flags(void *);
extern void FUN_00188fd0(void *, s64);
extern s32 FUN_0022bf70(Whirl *, Obj *);
extern Obj *handle_target(Handle *);
extern s32 FUN_00163408(f32, f32, Obj *, Owner *, u32, s32, f32 *, s32 *, V3 *);

static inline s32 level(s32 r)
{
    s32 v = r;

    if (D_003F7F60 >= 1 && D_003F7F60 <= 5)
        v = D_003F7F60;
    return v;
}

static inline f32 fmin_(f32 a, f32 b)
{
#ifdef __mips__
    f32 r;

    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
#else
    return a < b ? a : b;
#endif
}

static inline s32 hval(Handle *h) { return h->p != 0; }
void spell_whirlwind_update(Whirl *self)
{
    s32 n = 20;
    s32 i;
    f32 lo, hi, k;

    FUN_0022c738(self);
    if (D_003F736C.t % n == 0) {
        Info *info;

        lo = FUN_0019f790(self) / 60.0f * n;
        info = &self->hero->info;
        hi = lo + lo * FUN_001ac028(0, info->kind, info, D_003D8E50,
                                    D_003A9DE8[(u8)level(self->level)]);
        k = fmin_(self->power, 1.5f);
        lo *= k;
        hi *= k;
        for (i = 0; hval(&self->target[i]); i++) {
            Obj *o = handle_target(&self->target[i]);

            if (FUN_0022bf70(self, o)) {
                FUN_00188fd0(o, self->flags[i]);
                if (actor_get_flags(o) & ((s64)0x8000 << 18))
                    FUN_00163408(lo * 0.5f, hi * 0.5f, o, self->owner, 0x20, 0, 0, 0, 0);
                else
                    FUN_00163408(lo, hi, o, self->owner, 0x40000020, 0, 0, 0, 0);
            }
        }
        FUN_0022c2c8(self);
    }
}
