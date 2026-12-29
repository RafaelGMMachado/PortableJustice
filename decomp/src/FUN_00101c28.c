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
void *lump_get_entry(char *a, char *b, s32 f);
void *FUN_001a43f8(void *p, s32 n, f32 x);
void FUN_001a4840(void *p);
s32 lib_strstr(char *a, char *b);
void FUN_001a36b8(void *p);
extern char D_003F6D20[];

void *script_soundSequence(Vm *vm, Args *args) {
    Str a;
    Str b;
    void *p;
    char *s;

    FUN_0019d198(&a, vm, args->a);
    FUN_0019d198(&b, vm, args->b);
    s = FUN_0019d248(&a);
    p = FUN_001a43f8(lump_get_entry(s, FUN_0019d248(&b), 1), 0, 1.0f);
    FUN_001a4840(p);
    if (lib_strstr(FUN_0019d248(&b), D_003F6D20) != 0) {
        FUN_001a36b8(p);
    }
    return p;
}
