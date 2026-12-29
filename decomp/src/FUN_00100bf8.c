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
u64 actor_get_flags(Obj *o);

s32 script_showOnMap(Vm *vm, Args *args) {
    Str name;
    Obj *list[100];
    s32 i;

    FUN_0019d198(&name, vm, args->a);
    FUN_00184030(FUN_0019d240(&name), list, 100);
    if (args->b != 0) {
        for (i = 0; list[i] != 0; i++) {
            if (actor_get_flags(list[i]) & 0x80000) {
                list[i]->flags |= 0x80000000u;
            }
        }
    } else {
        for (i = 0; list[i] != 0; i++) {
            if (actor_get_flags(list[i]) & 0x80000) {
                list[i]->flags &= ~(u64) 0x80000000u;
            }
        }
    }
    return 0;
}
