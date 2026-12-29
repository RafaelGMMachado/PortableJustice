typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

f32 FUN_0019c268(f32);

struct Obj {
    char pad0[0x20];
    f32 a20;
    f32 a24;
    s32 a28;
    char pad2c[0x7C - 0x2C];
    f32 a7c;
};

s32 FUN_0033e980(void *arg0) {
    struct Obj *o = arg0;
    if (o->a28 == 0) {
        return 1;
    }
    if (o->a7c - FUN_0019c268(o->a24 - o->a20) > 0.001f) {
        return 1;
    }
    return 0;
}
