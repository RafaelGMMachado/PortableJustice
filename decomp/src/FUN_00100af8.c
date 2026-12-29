typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;
typedef struct Str { char s[0x104]; } Str;
typedef struct Args { s32 x0; s32 a; s32 b; s32 c; s32 d; s32 e; } Args;
typedef struct Vm Vm;
Str *FUN_0019d198(Str *out, Vm *vm, s32 arg);
char *FUN_0019d240(Str *s);
char *FUN_0019d248(Str *s);
void FUN_00119268(char *, s32, char *, s32);

s32 FUN_00100af8(Vm *vm, Args *args) {
    Str a;
    Str b;
    char *s;

    FUN_0019d198(&a, vm, args->a);
    FUN_0019d198(&b, vm, args->b);
    s = FUN_0019d248(&a);
    FUN_00119268(s, 1, FUN_0019d248(&b), 0x800);
    return 0;
}
