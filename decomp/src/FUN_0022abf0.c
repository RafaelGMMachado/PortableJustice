/* SpellWhirlwind: estado 1, o redemoinho gira enquanto o botao fica apertado. */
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

typedef struct Pad { char pad0[0xC]; s32 held; } Pad;
asm(".extern D_003F8DB0, 4");
asm(".extern D_003F8DBC, 4");
asm(".extern D_003F8DC0, 4");
extern s32 D_003F7F60;
extern s32 D_003A9DE8[];
extern char D_003D8ED0[];
extern struct { char *v; } D_003F8DB0;
extern char *D_003F8DBC;
extern s32 D_003F8DC0;
extern f32 FUN_001ac028(s32, s32, Info *, char *, s32);
extern Pad *player_pad_input(s32);
extern s32 FUN_001c98d8(Owner *, Pad *);
extern void FUN_001a4038(s32);
extern void FUN_0022bea8(Whirl *, f32);
extern void spell_whirlwind_update(Whirl *);
extern void FUN_0022b278(Whirl *, s32);

extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);

static inline s32 level(s32 r)
{
    s32 v = r;

    if (D_003F7F60 >= 1 && D_003F7F60 <= 5)
        v = D_003F7F60;
    return v;
}

static inline f32 lerp(f32 a, f32 b, f32 t) { return a + (b - a) * t; }

void FUN_0022abf0(Whirl *self)
{
    Info *info = &self->hero->info;
    s32 frames = FUN_001ac028(0, info->kind, info, D_003D8ED0, D_003A9DE8[(u8)level(self->level)]) * 60.0f;
    Pad *pad = player_pad_input(self->owner->player);
    f32 k;

    if (pad->held & 0x80) {
        D_003F8DC0 += 10;
        if (D_003F8DC0 >= 180)
            D_003F8DC0 = 180;
        if (self->timer < frames + D_003F8DC0 - 45) {
            self->power += 0.75f;
            if (self->power > 2.0f)
                self->power = 2.0f;
        }
    } else {
        self->power -= 0.035f;
        if (self->power < 1.0f)
            self->power = 1.0f;
    }
    FUN_0022bea8(self, self->x64);
    spell_whirlwind_update(self);
    k = lerp(0.0f, 10.0f, self->timer / 60.0f);
    if (k > 10.0f)
        k = 10.0f;
    FUN_0022b278(self, k * self->power);
    if (FUN_001c98d8(self->owner, pad))
        self->timer = frames + D_003F8DC0;
    if (self->timer >= frames + D_003F8DC0) {
        self->timer = 0;
        self->limit = FUN_001f4ba0(self->owner, D_003F8DB0.v, D_003F8DB0.v, 1, 0x802, 0, 0.05f);
        self->x7C = 8;
        self->x80 = 8;
        D_003F8DC0 = 0;
        self->x18 = 7;
        self->state = 2;
        self->power = 1.0f;
        FUN_001a43f8(lump_get_entry(*self->owner->mgr, D_003F8DBC, 1), self->owner, 1.0f);
        if (self->sound != -1) {
            FUN_001a4038(self->sound);
            self->sound = -1;
        }
    }
}
