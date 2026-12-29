/* Comando de script: configura um objeto existente por nome e índice, com nome opcional. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad[0x52C];
    /* 0x52C */ s32 id;
} Obj;

extern void debug_print(s32 level, char *fmt, ...);
extern void FUN_0019d198(void *tmp, void *ctx, s32 value);
extern char *FUN_0019d248(void *tmp);
extern Obj *FUN_0016df08(char *name, s32 index);
extern void FUN_0016e968(Obj *o, s32 v);
extern void FUN_0016e988(Obj *o, s32 v, char *name);
extern void FUN_0016ba78(Obj *o, f32 v);
extern char D_003C8770[];
extern char D_003C85A8[];
extern char D_003C87A0[];
extern char *D_003F736C;
extern struct { s32 v[2]; } D_003FACF8;

s32 script_briefMsg(void *ctx, u32 *args)
{
    char tmp[0x110];
    char tmp2[0x110];
    s32 n = args[0] >> 2;
    char *name;
    s32 index;
    s32 k;
    Obj *o;

    if (n < 2 || n > 3) {
        debug_print(4, D_003C8770);
        return -1;
    }
    FUN_0019d198(tmp, ctx, args[1]);
    name = 0;
    index = args[2];
    if (n == 3) {
        FUN_0019d198(tmp2, ctx, args[3]);
        name = FUN_0019d248(tmp2);
    }
    if ((u32)index >= 7) {
        debug_print(4, D_003C85A8, index);
        return -1;
    }
    o = FUN_0016df08(FUN_0019d248(tmp), index);
    if (!o) {
        debug_print(0x800, D_003C87A0, D_003F736C);
        return -1;
    }
    if (name) {
        k = 4;
        if (index ^ 2)
            k = 0;
        FUN_0016e968(o, *(s32 *)((char *)&D_003FACF8 + k));
        if (!name[0])
            FUN_0016e988(o, 1, name);
        else
            FUN_0016e988(o, 2, name);
        FUN_0016ba78(o, -1.0f);
    }
    return o->id;
}
