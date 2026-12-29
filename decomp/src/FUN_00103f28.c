/* Comando de script: cria um objeto por nome e índice e aplica o segundo nome. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s16 delta;
    s16 pad;
    void (*fn)(void *self, char *name);
} VEntry;

typedef struct {
    char pad[0x52C];
    /* 0x52C */ s32 id;
    char pad530[0x64C - 0x530];
    /* 0x64C */ VEntry *vt;
} Obj;

extern void debug_print(s32 level, char *fmt, ...);
extern void FUN_0019d198(void *tmp, void *ctx, s32 value);
extern char *FUN_0019d248(void *tmp);
extern Obj *FUN_0016ec38(char *name, s32 index);
extern void FUN_0016ec30(Obj *o, s32 v);
extern void FUN_0016ba78(Obj *o, f32 v);
extern char D_003C8630[];
extern char D_003C8678[];
extern char D_003C86C0[];
extern char *D_003F736C;
extern s32 D_003FACF8;

s32 script_tipMsgBtn(void *ctx, u32 *args)
{
    char tmp[0x110];
    char tmp2[0x110];
    s32 n = args[0] >> 2;
    s32 index;
    Obj *o;

    if (n != 3) {
        debug_print(4, D_003C8630, n);
        return -1;
    }
    FUN_0019d198(tmp, ctx, args[1]);
    index = args[2];
    FUN_0019d198(tmp2, ctx, args[3]);
    if ((u32)index >= 8) {
        debug_print(4, D_003C8678, index, 7);
        return -1;
    }
    o = FUN_0016ec38(FUN_0019d248(tmp), index);
    if (!o) {
        debug_print(4, D_003C86C0, D_003F736C);
        return -1;
    }
    {
        VEntry *e;
        char *self;

        FUN_0016ec30(o, D_003FACF8);
        e = &o->vt[13];
        self = (char *)o + e->delta;
        e->fn(self, FUN_0019d248(tmp2));
        FUN_0016ba78(o, -1.0f);
        return o->id;
    }
}
