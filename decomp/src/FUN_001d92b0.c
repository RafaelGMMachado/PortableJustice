#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct { u8 pad0[0xC]; VEnt *vt; } Item;
typedef struct { s32 f0; void *anim; } AnimEntry;
typedef struct { f32 time; f32 rate; u8 pad8[0x18]; } Track;
typedef struct { u8 pad0[4]; s8 count; u8 pad5[0x13]; Track track[1]; } Mixer;

typedef struct Hero {
    u8 pad0[4];
    u16 yaw;
    u8 pad6[0xA2];
    u8 mixer[8];
    void *curAnim;
    u8 padB4[0x14E];
    u16 moveYaw;
    u8 pad204[0x5C];
    AnimEntry *anims;
    u8 pad264[0x178];
    s32 f3DC;
    u8 pad3E0[0x1C8];
    s32 f5A8;
    u8 pad5AC[0x180];
    Item *items[21];
    u8 pad780[4];
    s32 item;
    u8 pad788[4];
    s32 f78C;
} Hero;

typedef struct {
    Hero *hero;
    s32 f4;
    s32 until;
} State;

typedef s32 (*UseFn)(void *, s32);

extern s32 D_003F736C;

extern void FUN_001cd850(Hero *, s32);
extern void FUN_001ca728(Hero *);
extern void FUN_001caf90(Hero *, s32);
extern void FUN_001ca4e8(Hero *, s32);
extern void FUN_001ca648(Hero *);
extern s32 FUN_001c8d40(Hero *, void *);
extern void FUN_00106a88(f32, void *, void *, s32);
extern void FUN_001d9660(Hero *);
extern s32 FUN_001085f8(void *);

/* Se o angulo entre movimento e frente permite, troca a animacao de golpe; senao usa o item (nomes sao hipoteses). */
void PlayerStateKnockDown_v1(State *self)
{
    Hero *h = self->hero;
    s16 d = h->moveYaw - h->yaw;
    Mixer *mix = (Mixer *)h->mixer;
    s32 which = 9;
    s32 dir = 0xD;
    void *anim;

    if (d >= -0x5FFF && d < 0x6000) {
        if ((u16)(d + 0x6000) < 0x4001) {
            which = 0xC;
            dir = 0x10;
        } else if ((u16)(d + 0x2000) < 0x4001) {
            which = 0xA;
            dir = 0xE;
        } else {
            which = 0xB;
            dir = 0xF;
        }
    }
    anim = h->anims[which].anim;
    if (!anim) {
        Item *it = h->items[h->item];
        VEnt *e = &it->vt[5];

        if (((UseFn)e->f)((char *)it + e->d, 0))
            h->f78C = 0;
        return;
    }
    FUN_001cd850(h, 2);
    FUN_001ca728(self->hero);
    FUN_001caf90(self->hero, 0);
    FUN_001ca4e8(self->hero, 0);
    self->hero->f3DC = 0;
    {
        Hero *p = self->hero;

        if (p->curAnim != p->anims[1].anim)
            FUN_001ca648(p);
    }
    self->hero->f5A8 = dir;
    if (!FUN_001c8d40(self->hero, anim)) {
        if (mix->count >= 5) {
            f32 *t;
            f32 *base = &mix->track[0].time;

            mix->track[mix->count - 1].rate = -1.0f / 12.0f;
            t = base + (mix->count - 1) * 8; /* 8 floats = uma faixa */
            if (*t > 1.0f)
                *t = 1.0f;
        }
    }
    FUN_00106a88(0.1f, mix, anim, 0x806);
    FUN_001d9660(self->hero);
    self->until = D_003F736C + FUN_001085f8(anim);
}
