/* Comando de script: cria um objeto do tipo 2 a partir de dois nomes. */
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
extern char D_003C8720[];

s32 script_setLevelInfo(void *ctx, u32 *args)
{
    char tmp[0x110];
    char tmp2[0x110];
    s32 n = args[0] >> 2;
    char *a;

    if (n != 2) {
        debug_print(4, D_003C8720, n);
        return -1;
    } else {
        FUN_0019d198(tmp, ctx, args[1]);
        FUN_0019d198(tmp2, ctx, args[2]);
        a = FUN_0019d248(tmp);
        return hud_pause_message_show(a, FUN_0019d248(tmp2), 2)->id;
    }
}
