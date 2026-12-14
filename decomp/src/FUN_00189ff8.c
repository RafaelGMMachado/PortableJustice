typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct Rumble {
    s32 f00;
    s32 active;    /* 0x04 */
    char pad08[0x24];
    s32 frames;    /* 0x2C */
    f32 strength;  /* 0x30 */
    f32 step;      /* 0x34 */
} Rumble;

extern s32 D_003F7DF8;
extern Rumble D_005ECA50[];
asm(".extern D_003F7DF8, 4");

void FUN_00189ff8(s32 i, f32 t, f32 v)
{
    if (D_005ECA50[i].active != 0 && D_003F7DF8 != 0) {
        s32 n = (s32)(t * 60.0f);
        s32 *p = &D_005ECA50[i].frames;

        if (*p < n) {
            if (v > 1.0f) {
                v = 1.0f;
            }
            if (v < 0.0f) {
                v = 0.0f;
            }
            *p = n;
            D_005ECA50[i].strength = v;
            D_005ECA50[i].step = v / (f32)n;
        }
    }
}
