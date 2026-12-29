/* Comando de script: cria (ou reconfigura) um objeto a partir de 1 a 3 argumentos e devolve seu id. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad[0x52C];
    /* 0x52C */ s32 id;
} Obj;

extern void debug_print(s32 level, char *fmt, ...);
extern void FUN_0019d198(void *tmp, void *ctx, s32 value);
extern char *FUN_0019d248(void *tmp);
extern void lib_strcpy(char *dst, char *src);
extern Obj *FUN_001712d8(void *mgr, char *name);
extern Obj *FUN_0016c368(char *name, char *kind, s32 v);
extern void FUN_0016ba78(Obj *o, f32 v);
extern void FUN_0016bf68(Obj *o, s32 v);
extern void FUN_0016b8c8(Obj *o, char *name);
extern void FUN_0016bf70(Obj *o, char *kind);

extern char D_003C8278[];
extern char D_003C8508[];
extern char D_003C8540[];
extern char D_003C8550[];
extern void *D_003F7AE0;

s32 script_counterMsg(void *ctx, u32 *args)
{
    s32 n = args[0] >> 2;
    char *name;
    char *kind;
    s32 v;
    Obj *o;
    char nameBuf[0x80];
    char kindBuf[0x80];
    char tmp[0x110];

    if (n < 1 || n > 3) {
        debug_print(4, D_003C8508);
        return -1;
    }
    name = D_003C8540;
    kind = D_003C8550;
    v = args[1];
    if (n >= 2) {
        FUN_0019d198(tmp, ctx, args[2]);
        lib_strcpy(nameBuf, FUN_0019d248(tmp));
        name = nameBuf;
    }
    if (n == 3) {
        FUN_0019d198(tmp, ctx, args[3]);
        lib_strcpy(kindBuf, FUN_0019d248(tmp));
        kind = kindBuf;
    }
    o = FUN_001712d8(D_003F7AE0, D_003C8278);
    if (!o) {
        o = FUN_0016c368(name, kind, v);
        FUN_0016ba78(o, -1.0f);
        if (!o)
            return -1;
    } else {
        if (v >= 0)
            FUN_0016bf68(o, v);
        if (n >= 2)
            FUN_0016b8c8(o, name);
        if (n >= 3)
            FUN_0016bf70(o, kind);
    }
    return o->id;
}
