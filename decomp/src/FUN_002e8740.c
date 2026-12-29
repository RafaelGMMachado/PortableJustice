typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

struct Self {
    char pad0[0x4B4];
    s32 state;        /* 0x4B4 */
    s32 f4B8;
    s32 st2;          /* 0x4BC */
};

extern f32 FUN_002ca258(void *);
extern s32 FUN_002cb490(void *);
extern void FUN_002cb4d0(void *);
extern s32 FUN_002cb710(f32);
extern void FUN_002e7dc8(void *);
extern void FUN_002e8890(void *);
extern void FUN_002e8920(void *);
extern s32 FUN_002cb948(void *);
extern s32 FUN_002e7ea0(void *);
extern s32 FUN_002e8508(void *, u32);
extern s32 FUN_002e8fd0(void *);
extern u32 D_003F7278;
extern struct { s32 v; } D_003FBCDC;

void FUN_002e8740(struct Self *self)
{
    u32 seed;

    if (self->state != 2) {
        if (self->state == 3) {
            FUN_002e8920(self);
        }
    } else {
        FUN_002e8890(self);
    }
    if (FUN_002cb490(self) != 0) {
        FUN_002cb4d0(self);
        FUN_002e7dc8(self);
    } else {
        if (self->st2 == D_003FBCDC.v) {
            FUN_002e8fd0(self);
            return;
        }
        if (FUN_002cb710(1.5f) != 0) {
            seed = (D_003F7278 * 0x19660D) + 0x3C6EF35F;
            D_003F7278 = seed;
            if ((s32)((u32)(seed >> 0x10) % 100U) < 0x14) {
                FUN_002e8508(self, seed);
                return;
            }
        }
        if ((FUN_002ca258(self) <= 84.0f) && (FUN_002cb948(self) != 0)) {
            FUN_002e7ea0(self);
        }
    }
}
