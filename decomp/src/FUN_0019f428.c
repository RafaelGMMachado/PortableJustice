#include "../include/common.h"

/* FUN_0019f428: desconta a energia do heroi ligada ao tempo decorrido desde a ultima chamada; devolve 0 quando
   a energia acaba. Nomes sao hipoteses. */

typedef struct { s16 delta; s16 index; f32 (*fn)(void *, s32, s32); } VEnt;

typedef struct {
    char pad0[0x378];
    VEnt *vt;
} Obj;

typedef struct {
    char pad0[0x368];
    s32 hero;
} Player;

typedef struct {
    s32 pad0;
    s32 pad4;
    s32 level;
    Obj *obj;
    Player *player;
    char pad14[0x14];
    s32 last;
} Self;

typedef struct {
    char pad0[0x44];
    f32 energy;
    char pad48[0x70];
} HeroState;

extern s32 D_003F736C;
extern s32 D_003F7F60;
extern u8 D_004C0120[];
extern HeroState D_006C2D60[];

extern s32 FUN_001116f0(u8 *);

s32 FUN_0019f428(Self *self, s32 reset)
{
    f32 scale = 1.0f;
    f32 v;
    s32 hero;
    f32 *energy;
    Obj *obj;
    VEnt *e;
    s32 level;
    char pad[144];

    if (reset) {
        self->last = D_003F736C;
    } else {
        s32 now = D_003F736C;
        s32 d = now - self->last;
        self->last = now;
        scale = (f32)d * 0.016666668f;
    }
    /* quadro de 144 bytes sem uso no original */
    asm("" : "=m"(pad));
    if (FUN_001116f0(D_004C0120)) {
        return 1;
    }
    obj = self->obj;
    hero = self->player->hero;
    e = &obj->vt[4];
    level = self->level;
    if (D_003F7F60 >= 1 && D_003F7F60 <= 5) {
        level = D_003F7F60;
    }
    v = e->fn((char *)obj + e->delta, level, hero) * scale;
    D_006C2D60[hero].energy -= v;
    if (D_006C2D60[hero].energy < 0.0f) {
        D_006C2D60[hero].energy = 0.0f;
        return 0;
    }
    return 1;
}
