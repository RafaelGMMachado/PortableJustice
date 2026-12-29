/* FUN_001c98d8: trata o botao de um poder do jogador; gasta energia ou avisa que nao pode (hipotese). */
#include "../include/common.h"

typedef struct Vt {
    s16 delta;
    s16 index;
    void *fn;
} Vt;

typedef struct Power {
    char p0[0x100];
    char data[0x378 - 0x100];   /* 0x100 */
    Vt *vtable;                 /* 0x378 */
} Power;

typedef struct Slot {
    s32 x0;
    s32 id;
} Slot;

typedef struct Player {
    char p0[0x44];
    f32 energy;                 /* 0x44 */
    f32 energyMax;              /* 0x48 */
    char p4C[0x6C - 0x4C];
    void *entity;               /* 0x6C */
    char p70[0x88 - 0x70];
    Slot slot[6];               /* 0x88 */
} Player;

typedef struct Pad {
    char p0[0xC];
    s32 held;                   /* 0x0C */
    s32 pressed;                /* 0x10 */
    s32 released;               /* 0x14 */
} Pad;

typedef struct Fx {
    s32 x0;
    s32 busy;
} Fx;

typedef struct FxList {
    char p0[0x60];
    s32 count;                  /* 0x60 */
    char p64[0x2E4 - 0x64];
    Fx *fx[10];                 /* 0x2E4 */
} FxList;

typedef struct Self {
    char p0[0x368];
    s32 player;                 /* 0x368 */
    char p36C[0x6F8 - 0x36C];
    char sound[0x784 - 0x6F8];  /* 0x6F8 */
    s32 state;                  /* 0x784 */
} Self;

extern Player D_006C2D60[];
extern s32 D_003FAD20[2];
extern s32 D_003F7F60;
extern s32 D_003F8608;
asm(".extern D_003F8608, 4");
extern char D_004C0120[];

extern s32 FUN_001cd0f0(s32 player);
extern s32 FUN_001cd158(s32 player, s32 i);
extern void FUN_001d2bd8(void *sound);
extern Power *FUN_0019f950(s32 id);
extern s32 FUN_001aa6d0(Player *player, void *data);
extern s32 FUN_001116f0(void *p);
extern s32 FUN_0019e5a0(void);
extern FxList *FUN_00296300(void);
extern void FUN_0017c7e8(Fx *fx);

static inline s32 pad_any(Pad *pad, s32 mask)
{
    if ((pad->pressed & mask) || (pad->held & mask) || (pad->released & mask))
        return 1;
    return 0;
}

static inline void warn_locked(Self *self, Pad *pad)
{
    s32 i;
    s32 n = FUN_001cd0f0(self->player);

    for (i = 0; i < n; i++) {
        if (pad->pressed & FUN_001cd158(self->player, i))
            FUN_001d2bd8(self->sound);
    }
}

static inline void flush_fx(FxList *list)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        if (list->fx[i] != 0 && list->fx[i]->busy == 0) {
            FUN_0017c7e8(list->fx[i]);
            list->fx[i] = 0;
            list->count--;
        }
    }
}

s32 FUN_001c98d8(Self *self, Pad *pad)
{
    s32 i;
    s32 n;

    if (D_006C2D60[self->player].energy < 0.1f) {
        if (pad_any(pad, D_003FAD20[self->player])) {
            warn_locked(self, pad);
        }
        return 0;
    }
    if ((u32)(self->state - 3) < 3)
        return 0;
    if (self->state == 12)
        return 0;
    if (!pad_any(pad, D_003FAD20[self->player]))
        return 0;
    n = FUN_001cd0f0(self->player);
    for (i = 0; i < n; i++) {
        if (pad->pressed & FUN_001cd158(self->player, i)) {
            Power *power = FUN_0019f950(D_006C2D60[self->player].slot[i].id);
            s32 level;

            if (power == 0)
                return 0;
            level = FUN_001aa6d0(&D_006C2D60[self->player], power->data);
            if (!((s32 (*)(void *, void *, s32))power->vtable[3].fn)(
                    (char *)power + power->vtable[3].delta, D_006C2D60[self->player].entity,
                    (u32)(D_003F7F60 - 1) > 4 ? level : D_003F7F60))
                return 0;
            if (level == 0)
                return 0;
            if (!FUN_001116f0(D_004C0120)) {
                if (D_006C2D60[self->player].energy <
                    ((f32 (*)(void *, s32, s32))power->vtable[4].fn)((char *)power + power->vtable[4].delta, level,
                                                                     self->player)) {
                    if (!FUN_0019e5a0()) {
                        FUN_001d2bd8(self->sound);
                        return 0;
                    }
                    D_006C2D60[self->player].energy = D_006C2D60[self->player].energyMax;
                }
            }
            if (!(D_003F8608 & 2)) {
                flush_fx(FUN_00296300());
                D_003F8608 |= 2;
            }
            return 1;
        }
    }
    return 0;
}
