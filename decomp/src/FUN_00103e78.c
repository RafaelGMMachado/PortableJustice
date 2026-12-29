/* Comando de script: devolve o id do objeto de um nome e índice. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad[0x52C];
    /* 0x52C */ s32 id;
} Obj;

extern void debug_print(s32 level, char *fmt, ...);
extern void FUN_0019d198(void *tmp, void *ctx, s32 value);
extern char *FUN_0019d248(void *tmp);
extern Obj *FUN_0016ec38(char *name, s32 index);
extern char D_003C8560[];
extern char D_003C85A8[];
extern char D_003C85D8[];
extern char *D_003F736C;

s32 script_tipMsg(void *ctx, u32 *args)
{
    char tmp[0x110];
    s32 n = args[0] >> 2;
    s32 index;
    Obj *o;

    if (n != 2) {
        debug_print(4, D_003C8560, n);
        return -1;
    }
    FUN_0019d198(tmp, ctx, args[1]);
    index = args[2];
    if ((u32)index >= 8) {
        debug_print(4, D_003C85A8, index);
        return -1;
    }
    o = FUN_0016ec38(FUN_0019d248(tmp), index);
    if (!o) {
        debug_print(0x800, D_003C85D8, D_003F736C);
        return -1;
    }
    return o->id;
}
