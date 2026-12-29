typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef struct Obj { u8 pad[0x188]; s32 f188; } Obj;
typedef struct Self { u8 pad0[0x490]; s32 state; u8 pad1[0x18]; s32 f4ac; u8 pad2[0x58]; Obj *obj; } Self;
void FUN_002da5e8(Self *);

void FUN_002dd3e8(Self *self) {
    if (self->state == 0x3C) {
        if (self->obj != 0)
            self->obj->f188 = 1;
    }
    if (self->state >= 0x78) {
        self->f4ac = 0;
        FUN_002da5e8(self);
    }
}
