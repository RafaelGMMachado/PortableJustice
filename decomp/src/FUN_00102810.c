#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Str { char s[0x104]; } Str;
typedef struct Args { s32 x0; s32 a; s32 b; s32 c; s32 d; s32 e; } Args;
typedef struct Vm Vm;
typedef struct VtE { s16 d; s16 pad; void *(*fn)(); } VtE;
typedef struct Obj { VtE *vt; u16 f4; } Obj;
typedef void (*PFS)(void *, void *);

extern Str *FUN_0019d198(Str *out, Vm *vm, s32 arg);
extern char *FUN_0019d240(Str *s);
extern char *FUN_0019d248(Str *s);
extern Obj *FUN_00184158(char *name);
extern void FUN_00184030(char *name, Obj **out, s32 max);
extern void debug_print(s32 level, char *fmt, ...);
extern char D_003C8378[];
extern char D_003C83A8[];

static inline void *get_value(Obj *o)
{
    VtE *e = &o->vt[1];
    return e->fn((char *)o + e->d);
}

s32 script_moveMonster(Vm *vm, Args *args)
{
    Str name;
    Str other;
    Obj *list[512];
    Obj *src;
    s32 i;

    FUN_0019d198(&name, vm, args->a);
    FUN_0019d198(&other, vm, args->b);
    src = FUN_00184158(FUN_0019d240(&other));
    if (!src) {
        debug_print(4, D_003C8378, FUN_0019d248(&other));
        return 0;
    }
    FUN_00184030(FUN_0019d240(&name), list, 512);
    for (i = 0; list[i] != 0; i++) {
        list[i]->f4 = src->f4;
        {
            Obj *o = list[i];
            VtE *e = &o->vt[2];
            char *self = (char *)o + e->d;

            ((PFS)e->fn)(self, get_value(src));
        }
    }
    if (i == 0) {
        debug_print(4, D_003C83A8, FUN_0019d248(&name));
    }
    return 0;
}
