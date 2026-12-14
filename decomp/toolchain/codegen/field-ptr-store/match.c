typedef signed char s8;
typedef short s16;
typedef int s32;
typedef float f32;

asm(".extern D_003F7B20, 4");
extern s32 D_003F7B20;
extern s32 FUN_00176f38(s32, s32, s32);

struct C { s32 stamp; s32 a; s32 b; s32 result; };

s32 FUN_00177090(struct C *c)
{
    s32 *r = &c->result;
    if (c->stamp != D_003F7B20) {
        *r = FUN_00176f38(c->a, c->b, 1);
        c->stamp = D_003F7B20;
    }
    return c->result;
}
