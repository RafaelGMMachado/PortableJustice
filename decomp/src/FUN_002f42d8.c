typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Obj__FUN_002f42d8 {
    char pad0[0x488];
    s32 f488;
    char pad48c[4];
    s32 f490;
    char pad494[4];
    f32 f498;
    f32 f49c;
    s32 f4a0;
    s32 f4a4;
    s32 f4a8;
    char pad4ac[0x1C];
    s32 f4c8;
};

void FUN_002cc230(void *, s32);
void FUN_002cc798(void *);
void FUN_002f4400(void *);

void FUN_002f42d8(struct Obj__FUN_002f42d8 *self)
{
    self->f490 = 0;
    self->f488 = 3;
    FUN_002cc798(self);
    self->f4a8 = 1;
    FUN_002cc230(self, 1);
    self->f4a0++;
    if (self->f4a0 == 1) {
        self->f49c = self->f498 * 0.5f;
    } else if (self->f4a0 == 2) {
        self->f49c = self->f498 * 0.25f;
    } else {
        self->f49c = -100.0f;
    }
    self->f4c8 = 0;
    FUN_002f4400(self);
}
