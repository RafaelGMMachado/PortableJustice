typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

asm(".extern D_003F8604, 2");

typedef struct { char pad0[872]; s32 f872; char pad1[92]; u16 f968; char pad2[2]; s32 f972; } O__FUN_001c4ef8;
typedef struct { char pad[6]; s8 b6; s8 b7; char rest[176]; } E__FUN_001c4ef8;
extern u16 D_003F8604;
extern E__FUN_001c4ef8 D_006C2D60[];

void FUN_001c4ef8(O__FUN_001c4ef8 *o) {
    E__FUN_001c4ef8 *e;
    s32 c;
    s32 x;

    if (o->f972 != 0) {
        return;
    }
    e = &D_006C2D60[o->f872];
    if (e->b6 <= 0) {
        return;
    }
    x = o->f968 - 1;
    o->f968 = x;
    if ((s16)x > 0) {
        return;
    }
    o->f968 = D_003F8604;
    c = (u8)e->b6 - 1;
    e->b6 = c;
    if ((s8)c > 0) {
        return;
    }
    e->b7 = 0;
    e->b6 = 0;
}
