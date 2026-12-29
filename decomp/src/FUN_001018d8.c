#include "../include/function_names.h"
#include "../include/common.h"
typedef struct Str { char s[0x104]; } Str;
typedef struct Args { s32 x0; s32 a; s32 b; s32 c; s32 d; s32 e; } Args;
typedef struct Vm Vm;
Str *FUN_0019d198(Str *out, Vm *vm, s32 arg);
char *FUN_0019d240(Str *s);
char *FUN_0019d248(Str *s);
typedef struct VtE { s16 d; s16 pad; void (*fn)(); } VtE;
typedef struct Obj { VtE *vt; char pad[0x1CC]; u64 flags; } Obj;
void FUN_00184030(char *name, Obj **out, s32 max);
typedef struct V3 { f32 x, y, z; } V3;
#define VCALL(o, n, T) ((T) (o)->vt[n].fn)
#define VTHIS(o, n) ((char *) (o) + (o)->vt[n].d)
Obj *FUN_00184158(char *name);
s32 FUN_001aea70(char *s);
void FUN_001489b0(u16 *out, s32 hash, f32, f32, f32, f32, f32, f32, f32, f32);
void FUN_001485d0(u16 *dst, u16 *src);
extern u16 D_003FC800[];
extern u16 D_003FC860[];

s32 script_addHelpMessageF(Vm *vm, Args *args) {
    u16 w1[256];
    u16 w2[256];
    Str a;
    Str b;

    FUN_0019d198(&a, vm, args->a);
    FUN_0019d198(&b, vm, args->c);
    FUN_001489b0(w1, FUN_001aea70(FUN_0019d248(&a)), (f32) args->b, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    FUN_001489b0(w2, FUN_001aea70(FUN_0019d248(&b)), (f32) args->d, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    FUN_001485d0(D_003FC800, w1);
    FUN_001485d0(D_003FC860, w2);
    return 0;
}
