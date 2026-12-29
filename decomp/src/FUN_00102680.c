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
void FUN_00182110(Obj *o);
void debug_print(s32 level, char *fmt, ...);
extern char D_003C8308[];

s32 script_deleteMonster(Vm *vm, Args *args) {
    Str name;
    Obj *list[512];
    s32 i;

    FUN_0019d198(&name, vm, args->a);
    FUN_00184030(FUN_0019d240(&name), list, 512);
    for (i = 0; list[i] != 0; i++) {
        FUN_00182110(list[i]);
    }
    if (i == 0) {
        debug_print(4, D_003C8308, FUN_0019d248(&name));
    }
    return 0;
}
