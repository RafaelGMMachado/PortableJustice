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
void sound_play(void *p, s32 n, f32 x, f32 y, f32 z);

s32 script_sound(Vm *vm, Args *args) {
    Str a;
    Str b;
    void *p;
    char *s;

    FUN_0019d198(&a, vm, args->a);
    FUN_0019d198(&b, vm, args->b);
    s = FUN_0019d248(&a);
    p = lump_get_entry(s, FUN_0019d248(&b), 1);
    if (p != 0) {
        sound_play(p, 0, 1.0f, 1.0f, 0.0f);
    }
    return 0;
}
