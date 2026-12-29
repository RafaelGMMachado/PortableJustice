#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;
typedef struct Str { char s[0x104]; } Str;
typedef struct Args { s32 x0; s32 a; s32 b; s32 c; s32 d; s32 e; } Args;
typedef struct Vm Vm;
Str *FUN_0019d198(Str *out, Vm *vm, s32 arg);
char *FUN_0019d240(Str *s);
char *FUN_0019d248(Str *s);
typedef struct VtE { s16 d; s16 pad; void (*fn)(); } VtE;
typedef struct Obj { VtE *vt; char pad[0x1CC]; u64 flags; } Obj;
void FUN_00184030(char *name, Obj **out, s32 max);
s32 script_trigger(Vm *vm, Args *args) {
    Str name;
    Obj *list[100];
    s32 i;

    FUN_0019d198(&name, vm, args->a);
    FUN_00184030(FUN_0019d240(&name), list, 100);
    for (i = 0; list[i] != 0; i++) {
        Obj *o = list[i];
        VtE *e = &o->vt[0x22];
        ((void (*)(void *, s32)) e->fn)((char *) o + e->d, args->b);
    }
    return 0;
}
