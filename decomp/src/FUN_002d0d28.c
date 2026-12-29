typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
typedef struct Self { u8 pad0[0x568]; u8 sub[0x2E8]; s32 f850; } Self;
s32 FUN_002cb4b0(void *);
void FUN_002cb4d0(Self *);
void FUN_002cb640(Self *, void *, f32);

void FUN_002d0d28(Self *self) {
    if (self->f850 != 0 && FUN_002cb4b0(self) != 0) {
        self->f850 = 0;
        FUN_002cb4d0(self);
        FUN_002cb640(self, self->sub, 12.0f);
    }
}
