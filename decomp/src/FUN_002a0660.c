#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef unsigned int u64_ __attribute__((mode(DI)));

typedef union {
    u64_ raw;
    struct {
    u32 active : 1;
    u32 loop : 1;
    u32 rising : 1;
    u32 frames : 3;
    u32 delay : 12;
    u32 rest : 14;
    u16 cur;
    u16 limit;
    } f;
} AnimInfo;

typedef union {
    u64_ raw;
    struct {
    u32 frame : 3;
    u32 timer : 12;
    u32 rest : 17;
    u32 pad;
    } f;
} AnimState;

typedef struct {
    u8 pad0[0x58];
    AnimInfo info;
    AnimState state;
} Obj;

extern s32 FUN_002a0968(Obj *self);
extern s32 FUN_002a09e0(Obj *self);
extern void FUN_00181ce8(Obj *self);
extern void FUN_00181d58(Obj *self);

void Spawner_v23(Obj *self)
{
    if (!(self->info.raw & 1)) {
        return;
    }
    if (self->info.f.limit != 0 && self->info.f.cur >= self->info.f.limit) {
        self->info.f.active = 0;
        return;
    }
    self->state.f.frame = FUN_002a0968(self);
    if (!(self->info.raw & 4)) {
        if (self->info.raw & 2) {
            if (!(self->state.raw & 7)) {
                self->info.f.rising = 1;
                self->state.f.timer = 0;
                FUN_00181ce8(self);
            }
        } else if (((u32)self->state.raw & 7) < self->info.f.frames) {
            self->info.f.rising = 1;
            FUN_00181ce8(self);
        }
    } else if (!(self->state.raw & 0x7FF8)) {
        if (FUN_002a09e0(self)) {
            if (((u32)self->state.raw & 7) == self->info.f.frames) {
                self->info.f.rising = 0;
                FUN_00181d58(self);
            }
            self->state.f.timer = self->info.f.delay;
        }
    } else {
        self->state.f.timer--;
    }
}
