/* FUN_001e4d58: entrada de um estado do heroi (freia na acao 8 ou levanta do tipo 2) e
 * encerra a acao. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void (*fn)(); } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Hero {
    VEnt *vt;               /* 0x000 */
    char pad4[0xC];
    u8 f10;                 /* 0x010 */
    char pad11[0x5B];
    s32 f6C;                /* 0x06C */
    char pad70[0x2F8];
    s32 kind;               /* 0x368 */
    char pad36C[0x70];
    s32 f3DC;               /* 0x3DC */
    char pad3E0[0x27];
    u8 f407;                /* 0x407 */
    char pad408[0x37C];
    s32 mode;               /* 0x784 */
    char pad788[0x10];
    s32 state;              /* 0x798 */
} Hero;
typedef struct Info { char pad[0x15C]; s32 f15C; } Info;
typedef struct Self {
    Hero *hero;
    s32 start;
    char pad8[0x10];
    Info *info;             /* 0x18 */
    s32 kind;               /* 0x1C */
} Self;
typedef struct Def { s32 type; char pad[0xB4]; } Def;

extern s32 D_003F736C;
extern f32 D_003F737C;
extern Def D_006C2D60[];

extern s32 FUN_001ca4f0(Hero *hero);
extern void FUN_001ca728(Hero *hero);
extern void FUN_001caf90(Hero *hero, s32 v);
extern void FUN_001ca4e8(Hero *hero, s32 v);

static inline Obj *get_sub(Hero *h) {
    VEnt *e = &h->vt[39];
    return ((Obj *(*)(void *))e->fn)((char *)h + e->delta);
}

static inline Obj *get_phys(Hero *h) {
    VEnt *e = &h->vt[35];
    return ((Obj *(*)(void *))e->fn)((char *)h + e->delta);
}

static inline s32 sub_flags(Obj *o) {
    VEnt *e = &o->vt[8];
    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void sub_set(Obj *o, s32 v) {
    VEnt *e = &o->vt[9];
    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, v);
}

static inline void set_speed(Obj *o, f32 v) {
    VEnt *e = &o->vt[10];
    ((void (*)(void *, f32))e->fn)((char *)o + e->delta, v);
}

void PlayerBotStateNormal_v1(Self *self) {
    if (self->hero->mode == 8) {
        self->hero->f3DC = 1;
        if ((self->hero->f407 ^ 1) & 1) {
            set_speed(get_phys(self->hero), -D_003F737C * (1.0f / 60.0f) * 0.02f);
        } else {
            set_speed(get_phys(self->hero), 0.0f);
        }
    } else if (D_006C2D60[self->hero->kind].type == 2) {
        self->hero->f6C = 0;
        if (sub_flags(get_sub(self->hero)) & 1) {
            self->hero->f10 >>= 1;
        }
        sub_set(get_sub(self->hero), 0);
    }
    self->start = D_003F736C;
    {
        s32 k = self->info->f15C;

        if (k == 0)
            self->kind = 0;
        else if (k == 1)
            self->kind = k;
        else if (k == 2)
            self->kind = k;
    }
    if (FUN_001ca4f0(self->hero) == 2 || FUN_001ca4f0(self->hero) == 5 || self->hero->state == 2 ||
        self->hero->state == 5) {
        FUN_001ca728(self->hero);
        FUN_001caf90(self->hero, 0);
        FUN_001ca4e8(self->hero, 0);
    }
}
