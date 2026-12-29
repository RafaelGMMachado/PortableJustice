typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;
typedef struct Str { char s[0x104]; } Str;
typedef struct Args { s32 x0; s32 a; s32 b; s32 c; s32 d; s32 e; } Args;
typedef struct Vm Vm;
Str *FUN_0019d198(Str *out, Vm *vm, s32 arg);
char *FUN_0019d240(Str *s);
char *FUN_0019d248(Str *s);
s32 FUN_0010d9d8(s32, char *, s32, s32, f32, f32, f32);
extern s32 D_003FABF8;

s32 FUN_00100648(Vm *vm, Args *args) {
    Str name;
    f32 v;

    FUN_0019d198(&name, vm, args->a);
    v = (f32) args->b / 100.0f;
    FUN_0010d9d8(D_003FABF8, FUN_0019d240(&name), 0, 0, v, 3.0f, 120.0f);
    return 0;
}
