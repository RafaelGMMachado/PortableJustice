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
    u8 pad0[0x214];
    void *anim;
} Data;

typedef struct {
    u8 pad0[0xA8];
    u8 anim[6];
    u16 flags;
    void *curB0;
    u8 padB4[0xD0 - 0xB0 - sizeof(void *)];
    void *curD0;
    u8 padD4[0x260 - 0xD0 - sizeof(void *)];
    Data *data;
    u8 pad264[0x5F8 - 0x260 - sizeof(Data *)];
    u8 ctl[0x72C - 0x5F8];
    Item *items[22];
    s32 item;
    s32 pad788;
    s32 state;
} Obj;

typedef struct {
    Obj *obj;
    s32 pad4;
    s32 frame;
} Self;

typedef struct {
    u8 pad0[0x18];
    f32 x;
    f32 y;
} Input;

extern s32 D_003F736C;
extern f32 sqrtf(f32);
extern void FUN_00108588(void *anim, s32 arg);
extern void FUN_00106a88(f32 blend, void *anim, void *clip, s32 flags);
extern void FUN_001c5478(Obj *obj, s32 a, Input *in, s32 b);
extern void FUN_001d4b08(void *ctl, Input *in, f32 a, f32 b);

static inline void set_state(Obj *o, s32 state)
{
    Item *it = o->items[o->item];

    if (it->vt[5].fn((char *)it + it->vt[5].delta, state)) {
        o->state = state;
    }
}

static inline void reset_clips(Self *self)
{
    self->obj->curB0 = self->obj->data->anim;
    self->obj->curD0 = self->obj->data->anim;
}

void PlayerStateFlyStop_v3(Self *self, Input *in)
{
    if (D_003F736C == self->frame - 2) {
        reset_clips(self);
        FUN_00108588(self->obj->anim, -1);
        FUN_00106a88(0.1f, self->obj->anim, self->obj->data->anim, 0x802);
    } else if (self->obj->flags & 0x80) {
        self->obj->flags &= ~0x80;
        set_state(self->obj, 8);
    } else {
        FUN_001c5478(self->obj, 0, in, 0);
        FUN_001d4b08(self->obj->ctl, in, 0.0f, 0.0f);
        if (sqrtf(in->x * in->x + in->y * in->y) > 0.001f) {
            reset_clips(self);
            set_state(self->obj, 8);
        }
    }
}
