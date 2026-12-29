#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct {
    s16 delta;
    s16 pad;
    s32 (*fn)(void *, s32);
} VEnt;

typedef struct {
    u8 pad0[0xC];
    VEnt *vt;
} Item;

typedef struct {
    s32 a0;
    s32 cnt;
} Res;

typedef struct {
    u8 pad0[0x34];
    Res *x34;
    u8 pad38[0x44 - 0x34 - sizeof(Res *)];
    Res *x44;
    u8 pad48[0x24C - 0x44 - sizeof(Res *)];
    Res *x24C;
} Data;

typedef struct {
    f32 time;
    f32 speed;
    u8 pad8[0x18];
} Track;

typedef struct {
    u8 pad0[4];
    s8 n;
    u8 pad5[0x18 - 5];
    Track track[5];
} Ctr;

typedef struct {
    u8 pad0[0xA8];
    Ctr ctl;
    u8 padCtl[0x260 - 0xA8 - sizeof(Ctr)];
    Data *data;
    u8 pad264[0x368 - 0x260 - sizeof(Data *)];
    s32 player;
    u8 pad36C[0x3DC - 0x36C];
    s32 x3DC;
    u8 pad3E0[0x72C - 0x3E0];
    Item *items[22];
    s32 item;
    s32 state;
    s32 prev;
} Obj;

typedef struct {
    Obj *obj;
    s32 pad4;
    s32 end;
} Self;

extern struct { s32 v; } D_003F736C;
extern s8 D_003F7D58;
extern void FUN_001c87a0(s32 player, s16 event);
extern void FUN_001ca728(Obj *o);
extern void FUN_001caf90(Obj *o, s32 a);
extern void FUN_001ca4e8(Obj *o, s32 v);
extern s32 player_is_present(s32 player);
extern s32 FUN_001085f8(Res *r);
extern void *FUN_00106938(void *ctl, Res *r, s32 mask, f32 x, f32 y);

static inline void set_state(Obj *o, s32 state)
{
    Item *it = o->items[o->item];

    if (it->vt[5].fn((char *)it + it->vt[5].delta, state)) {
        o->prev = state;
    }
}

/* A base da trilha vem como parametro para o endereco sair antes do indice. */
static inline f32 *track_time(Track *tr, s32 i)
{
    return &tr[i].time;
}

static inline Res *state_clip(Obj *o)
{
    if (o->x3DC) {
        return o->data->x24C;
    }
    if (o->state == 15) {
        return o->data->x34;
    }
    return o->data->x44;
}

/* Entrada no estado: limpa flags, segura a animacao atual e toca a do estado. */
void PlayerStateHitReact_v1(Self *self)
{
    Obj *o;
    Res *clip;

    FUN_001c87a0(self->obj->player, 0x11);
    FUN_001ca728(self->obj);
    FUN_001caf90(self->obj, 0);
    FUN_001ca4e8(self->obj, 0);
    if (player_is_present(self->obj->player)) {
        D_003F7D58 = 1;
    }
    if (self->obj->ctl.n >= 5) {
        self->obj->ctl.track[self->obj->ctl.n - 1].speed = -1.0f / 12.0f;
        {
            f32 *t = track_time(self->obj->ctl.track, self->obj->ctl.n - 1);

            if (*t > 1.0f) {
                *t = 1.0f;
            }
        }
    }
    o = self->obj;
    clip = state_clip(o);
    if (clip) {
        self->end = D_003F736C.v + FUN_001085f8(clip);
        FUN_00106938(&self->obj->ctl, clip, 0x802, 0.1f, 0.1f);
    } else {
        set_state(o, o->state);
    }
}
