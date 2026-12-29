/* Comando de script: cria um objeto a partir de dois nomes e um tipo. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad[0x52C];
    /* 0x52C */ s32 id;
} Obj;

extern void debug_print(s32 level, char *fmt, ...);
extern void FUN_0019d198(void *tmp, void *ctx, s32 value);
extern char *FUN_0019d248(void *tmp);
extern Obj *hud_pause_message_show(char *a, char *b, s32 v);
extern char D_003C8800[];
extern char D_003C8830[];
extern char D_003C8860[];
extern char *D_003F736C;

s32 script_pauseMsg(void *ctx, u32 *args)
{
    char tmp[0x110];
    char tmp2[0x110];
    s32 type;
    char *a;
    Obj *o;

    if (args[0] >> 2 != 3) {
        debug_print(4, D_003C8800);
        return -1;
    }
    FUN_0019d198(tmp, ctx, args[1]);
    FUN_0019d198(tmp2, ctx, args[2]);
    type = args[3];
    if ((u32)type >= 5) {
        debug_print(4, D_003C8830, type);
        return -1;
    }
    a = FUN_0019d248(tmp);
    o = hud_pause_message_show(a, FUN_0019d248(tmp2), type);
    if (!o) {
        debug_print(0x800, D_003C8860, D_003F736C);
        return -1;
    }
    return o->id;
}
