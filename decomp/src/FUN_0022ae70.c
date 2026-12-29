/* SpellWhirlwind: estado 2, o redemoinho se desfaz e o poder termina. */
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

asm(".extern D_003FB45C, 4");
asm(".extern D_003FB458, 4");
asm(".extern D_003F8DC4, 4");
asm(".extern D_003F8DC8, 4");
asm(".extern D_003F8DCC, 4");
extern s32 D_003FB45C;
extern f32 D_003FB458;
extern f32 D_003F8DC4;
extern f32 D_003F8DC8;
extern f32 D_003F8DCC;
extern void FUN_0022b278(Whirl *, s32);
extern void FUN_0022bea8(Whirl *, f32);
extern void spell_whirlwind_update(Whirl *);
extern void spell_whirlwind_release(Whirl *);

extern char D_006C60C0[], D_006C6118[], D_006C6170[], D_006C61C8[], D_006C6220[];
extern void FUN_0018b530(char *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32);

static inline f32 lerp(f32 a, f32 b, f32 t) { return a + (b - a) * t; }

void FUN_0022ae70(Whirl *self)
{
    f32 t, h;
    s32 c0, c2, c3, n0, n1, n2, n3, n4, k;

    if (D_003FB45C == 0) {
        D_003FB45C = 1;
        D_003FB458 = self->x64;
    }
    t = (f32)self->timer / (f32)self->limit;
    c0 = lerp(9.0f, 0.0f, t);
    n0 = lerp(D_003F8DC4, 0.0f, t);
    n1 = lerp(D_003F8DC8, 0.0f, t);
    n2 = lerp(D_003F8DCC, 0.0f, t);
    c2 = lerp(3.0f, 0.0f, t);
    n3 = lerp(20.0f, 0.0f, t);
    c3 = lerp(40.0f, 0.0f, t);
    n4 = lerp(75.0f, 0.0f, t);
    k = lerp(10.0f, 0.0f, t);
    h = lerp(D_003FB458, 0.0f, t);
    FUN_0018b530(D_006C60C0, 35, 37, 20, n0, 129, 83, 55, 55.0f, 40.0f, 10.0f, c0, 0, 1, 6, 0);
    FUN_0018b530(D_006C6118, 35, 37, 20, n1, 95, 63, 35, 55.0f, 40.0f, 10.0f, c0, 0, 0, 6, 0);
    FUN_0018b530(D_006C6170, 35, 37, 20, n2, 95, 63, 35, 45.0f, 35.0f, 0.0f, c2, 1, 0, 6, 0);
    FUN_0018b530(D_006C61C8, 0, 0, 0, n3, 0, 0, 0, 20.0f, 2.0f, 0.0f, c3, 0, 0, 6, 0);
    FUN_0018b530(D_006C6220, 35, 25, 15, n4, 35, 25, 15, 30.0f, 2.0f, 10.0f, 0, 0, 1, 6, 0);
    FUN_0022b278(self, k > -1 ? k : 0);
    FUN_0022bea8(self, h);
    if (self->timer < self->limit / 2)
        spell_whirlwind_update(self);
    if (self->timer > self->limit) {
        VEnt *e;

        self->limit = 0;
        self->timer = 0;
        spell_whirlwind_release(self);
        e = &((VEnt *)self->vt)[2];
        ((void (*)(void *))e->fn)((char *)self + e->delta);
    }
}
