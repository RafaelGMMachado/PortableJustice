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
void floor_sprite_add_rotated(V3 *pos, s32 a, s32 b, s32 c, s32 d, f32 e);

s32 script_addExpandingPool(Vm *vm, Args *args) {
    Str a;
    Obj *o;
    V3 pos;

    FUN_0019d198(&a, vm, args->a);
    o = FUN_00184158(FUN_0019d240(&a));
    pos = *VCALL(o, 1, V3 *(*)(void *))(VTHIS(o, 1));
    floor_sprite_add_rotated(&pos, 0, 10, 2, 0, (f32) args->c);
    return 0;
}
