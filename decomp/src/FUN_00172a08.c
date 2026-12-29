typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct { u8 a[8]; s32 b; } V3__FUN_00172a08;
struct Cfg__FUN_00172a08 {
    V3__FUN_00172a08 pos;
    char padc[0x18];
    u8 c24[8];
    u8 c2c[8];
    s32 f34;
};
extern struct Cfg__FUN_00172a08 D_00576068;

void FUN_00172a08(struct Cfg__FUN_00172a08 *d)
{
    d->pos = D_00576068.pos;
    d->c2c[0] = D_00576068.c2c[0];
    d->c2c[1] = D_00576068.c2c[1];
    d->c2c[2] = D_00576068.c2c[2];
    d->c2c[3] = D_00576068.c2c[3];
    d->c2c[4] = D_00576068.c2c[4];
    d->c2c[5] = D_00576068.c2c[5];
    d->c2c[6] = D_00576068.c2c[6];
    d->c2c[7] = D_00576068.c2c[7];
    d->c24[0] = D_00576068.c24[0];
    d->c24[1] = D_00576068.c24[1];
    d->c24[2] = D_00576068.c24[2];
    d->c24[3] = D_00576068.c24[3];
    d->c24[4] = D_00576068.c24[4];
    d->c24[5] = D_00576068.c24[5];
    d->c24[6] = D_00576068.c24[6];
    d->c24[7] = D_00576068.c24[7];
    d->f34 = D_00576068.f34;
}
