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
void FUN_00169cf8(V3 *pos, s32 hash);

s32 script_showCompass(Vm *vm, Args *args) {
    Str a;
    Str b;
    Obj *o;
    V3 pos;

    FUN_0019d198(&a, vm, args->a);
    FUN_0019d198(&b, vm, args->b);
    o = FUN_00184158(FUN_0019d240(&a));
    pos = *VCALL(o, 1, V3 *(*)(void *))(VTHIS(o, 1));
    FUN_00169cf8(&pos, FUN_001aea70(FUN_0019d248(&b)));
    return 0;
}
