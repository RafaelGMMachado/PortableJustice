typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct E { f32 a, b, c, d; s32 e; } E;
void *FUN_0017c778(s32);
E *FUN_0027de38(void *, s32);

E *FUN_00294738(E **arg0, s32 arg1) {
    E **slot;
    E *src;
    E *dst;

    slot = arg0 + arg1;
    if (*slot == 0) {
        *slot = FUN_0027de38(FUN_0017c778(0x14), arg1);
    }
    dst = FUN_0017c778(0x14);
    src = *slot;
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
    dst->e = src->e;
    return dst;
}
