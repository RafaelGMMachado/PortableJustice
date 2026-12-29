/* FUN_00243ed8 (SpellGothamGirl): cria os quatro rastros dos ossos do dono, até o fim da animação. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
/* entrada da vtable do g++ 2.95 */
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Weapon {
    char p00[0xC];
    VE *vt;                 /* 0x0C */
} Weapon;

typedef struct Actor {
    VE *vt;                 /* 0x000 */
    s16 ang;                /* 0x004 */
    char p006[0xA2];
    char pool[0x1B8];       /* 0x0A8 */
    void **names;           /* 0x260 */
    char p264[0x104];
    s32 slot;               /* 0x368 */
    char p36C[0x2C4];
    s32 f630;               /* 0x630 */
    char p634[0xF8];
    Weapon *weapon[22];     /* 0x72C */
    s32 cur;                /* 0x784 */
    s32 f788;               /* 0x788 */
    s32 f78C;               /* 0x78C */
} Actor;

typedef struct Info { char p00[0x48]; u8 kind; } Info;

typedef struct Def {
    char p000[0x100];
    char name[0x208];       /* 0x100 */
    Info info;              /* 0x308 */
} Def;

/* golpe da animação: quando acontece e o osso atingido */
typedef struct Hit { f32 time; s32 bone; } Hit;

typedef struct SpellGothamGirl {
    s32 f00;
    u32 seed;               /* 0x04 */
    s32 level;              /* 0x08 */
    Def *def;               /* 0x0C */
    Actor *o;               /* 0x10 */
    s32 f14;
    s32 f18;                /* 0x18 */
    char p1C[0x10];
    VE *vt;                 /* 0x2C */
    Hit hit[6];             /* 0x30 */
    s32 count;              /* 0x60 */
    s32 cur;                /* 0x64 */
    s32 end;                /* 0x68 */
    void *anim;             /* 0x6C */
    s32 ev;                 /* 0x70 */
} SpellGothamGirl;

typedef SpellGothamGirl Self;

extern s32 D_003F736C;
extern s32 FUN_00122e68(Actor *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32);

void FUN_00243ed8(Self *self)
{
    FUN_00122e68(self->o, self->end - D_003F736C, 4, 6, 2500, 24, 8, 48, 0.25f, 1.0f, 0.5f, 200);
    FUN_00122e68(self->o, self->end - D_003F736C, 5, 7, 2500, 24, 8, 48, 0.25f, 1.0f, 0.5f, 200);
    FUN_00122e68(self->o, self->end - D_003F736C, 6, 2, 1250, 24, 8, 48, 0.25f, 1.0f, 0.5f, 200);
    FUN_00122e68(self->o, self->end - D_003F736C, 7, 3, 1250, 24, 8, 48, 0.25f, 1.0f, 0.5f, 200);
}
