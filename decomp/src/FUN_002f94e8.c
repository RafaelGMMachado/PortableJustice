typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef struct Self { u8 pad0[0xB0]; s32 fb0; u8 pad1[0x10]; s32 fc4; u8 pad2[0x318]; u8 sub[4]; } Self;
void FUN_00106a88(f32, void *, s32, s32);

void FUN_002f94e8(Self *self, s32 a, s32 b) {
    s32 id = 0x1206;
    if (b)
        id++;
    FUN_00106a88(0.1f, self->sub, a, id);
    self->fc4 = a;
    self->fb0 = 0;
}
