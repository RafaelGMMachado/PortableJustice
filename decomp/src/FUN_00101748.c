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
void **Trigger_type(void);
typedef struct Ent { VtE *vt; char pad[0x70]; s32 f74; s32 f78; } Ent;
void FUN_00184180(void *mgr, Ent **out, s32 max);

s32 script_objInPlayerTrig(Vm *vm, Args *args) {
    Ent *list[50];
    Str name;
    Obj *o;
    Ent **p;

    FUN_0019d198(&name, vm, args->a);
    o = FUN_00184158(FUN_0019d240(&name));
    if (o != 0) {
        FUN_00184180(*Trigger_type(), list, 50);
        for (p = list; *p != 0; p++) {
            Ent *e = *p;
            if ((e->f74 != 0 || e->f78 != 0) && VCALL(e, 45, s32 (*)(void *, Obj *))(VTHIS(e, 45), o) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
