/* Comando de script: define o tempo (min:seg) de um objeto da fase. */
#include "../include/function_names.h"
#include "../include/common.h"

extern void debug_print(s32 level, char *fmt, ...);
extern void *FUN_001712d8(void *mgr, char *name);
extern void FUN_0016fe68(void *o, s32 secs, s32 flag);
extern char D_003C8460[];
extern char D_003C82A8[];
extern void *D_003F7AE0;

s32 script_timerMsgSetTime(void *ctx, u32 *args)
{
    s32 flag;
    s32 min;
    s32 sec;
    void *o;

    if (args[0] >> 2 != 3) {
        debug_print(4, D_003C8460);
        return -1;
    }
    flag = args[3] != 0;
    sec = args[2];
    min = args[1];
    o = FUN_001712d8(D_003F7AE0, D_003C82A8);
    if (!o)
        return -1;
    FUN_0016fe68(o, min * 60 + sec, flag);
    return 0;
}
