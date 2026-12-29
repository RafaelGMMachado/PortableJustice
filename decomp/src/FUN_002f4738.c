typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
extern u8 D_006CCAB0[];
void FUN_002cb748(void *, void *);
s32 FUN_002ca5a0(void *, void *);
void FUN_002f4790(void *);

void FUN_002f4738(void *self) {
    FUN_002cb748(self, D_006CCAB0);
    if (FUN_002ca5a0(self, D_006CCAB0) < 10)
        FUN_002f4790(self);
}
