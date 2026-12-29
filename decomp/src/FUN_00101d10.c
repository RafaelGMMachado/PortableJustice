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
typedef struct IV3 { s32 x, y, z; } IV3;
void amx_GetAddr(Vm *vm, s32 arg, IV3 **out);
void *FUN_0017b380(s32 n);
s32 LightEffect_construct(void *, V3 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
typedef struct A13 { s32 x0; s32 a; s32 v[11]; } A13;
static inline void set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->z = z; v->y = y; }

s32 script_lightEffect(Vm *vm, A13 *args) {
    IV3 *src;
    V3 pos;

    amx_GetAddr(vm, args->a, &src);
    set(&pos, (f32) src->x, (f32) src->y, (f32) src->z);
    LightEffect_construct(FUN_0017b380(200), &pos, 0, 0,
                 (f32) args->v[1], (f32) args->v[2], (f32) args->v[3], (f32) args->v[4],
                 (f32) args->v[5], (f32) args->v[6], (f32) args->v[7], (f32) args->v[8],
                 (f32) args->v[9], (f32) args->v[10], 1.0f, (f32) args->v[0] * 0.01f);
    return 0;
}
