/* SpellWhirlwind: estado 0, prepara os raios, o som e a animacao. */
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

asm(".extern D_003F8DAC, 4");
asm(".extern D_003F8DB8, 4");
asm(".extern D_003F7F60, 4");
extern s32 D_003F7F60;
extern struct { char *p; } D_003F8DAC;
extern char *D_003F8DB8;
extern V3 D_004D5838;

#ifdef __mips__
extern s32 FUN_0018eb40(V3 *, V3 *, f32, f32, s32, s32, u32);
#else
extern s32 FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif
extern void *lump_get_entry(char *, char *, s32);
extern s32 FUN_001a43f8(void *, Owner *, f32);
extern void FUN_001a36b8(s32);
extern s32 FUN_001f4ba0(Owner *, char *, char *, s32, s32, void **, f32);

static inline s32 level(s32 r)
{
    s32 v = r;

    if (D_003F7F60 >= 1 && D_003F7F60 <= 5)
        v = D_003F7F60;
    return v;
}

void FUN_0022aab0(Whirl *self)
{
    s32 i;

    if (self->timer > self->limit) {
        for (i = 0; i < 32; i++) {
            if (i < 3 && level(self->level) >= 4)
#ifdef __mips__
                self->beam[i] = FUN_0018eb40(&D_004D5838, &D_004D5838, 65.0f, 0.5f, 150, 16, 0xFF7864FF);
#else
                self->beam[i] = FUN_0018eb40(&D_004D5838, &D_004D5838, 150, 16, 0xFF7864FF, 65.0f, 0.5f);
#endif
        }
        if (self->sound == -1) {
            self->sound = FUN_001a43f8(lump_get_entry(*self->owner->mgr, D_003F8DB8, 1), self->owner, 1.0f);
            FUN_001a36b8(self->sound);
        }
        self->timer = 0;
        self->limit = FUN_001f4ba0(self->owner, D_003F8DAC.p, D_003F8DAC.p, 1, 0x803, 0, 0.05f);
        self->state = 1;
        self->x18 = 0;
    }
}
