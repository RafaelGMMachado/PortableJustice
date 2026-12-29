/* Comando de script: cria um objeto a partir de dois nomes e um tipo e aplica o terceiro nome. */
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
extern Obj *hud_pause_message_show(char *a, char *b, s32 v);
extern char D_003C88C0[];
extern char D_003C88F8[];
extern char D_003C8928[];
extern char *D_003F736C;

s32 script_pauseMsgCB(void *ctx, u32 *args)
{
    char tmp[0x110];
    char tmp2[0x110];
    char tmp3[0x110];
    s32 type;
    char *a;
    Obj *o;

    if (args[0] >> 2 != 4) {
        debug_print(4, D_003C88C0);
        return -1;
    }
    FUN_0019d198(tmp, ctx, args[1]);
    FUN_0019d198(tmp2, ctx, args[2]);
    type = args[3];
    FUN_0019d198(tmp3, ctx, args[4]);
    if ((u32)type >= 5) {
        debug_print(4, D_003C88F8, type);
        return -1;
    }
    a = FUN_0019d248(tmp);
    o = hud_pause_message_show(a, FUN_0019d248(tmp2), type);
    if (!o) {
        debug_print(0x800, D_003C8928, D_003F736C);
        return -1;
    }
    {
        VEntry *e = &o->vt[13];
        char *self = (char *)o + e->delta;

        e->fn(self, FUN_0019d248(tmp3));
        return o->id;
    }
}
