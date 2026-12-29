/* Comando de script: dispara um efeito (índice 0 a 3) com um valor e devolve 0 se aceito. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s16 delta;
    s16 pad;
    s32 (*fn)(void *self, s32 a, void *b);
} VEntry;

typedef struct {
    VEntry *vt;
} Mgr;

extern void debug_print(s32 level, char *fmt, ...);
extern void *FUN_001488f8(void *tmp, f32 v, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, char *name);
extern void string_manager_create(void);
extern Mgr *D_003F81D0;
extern char D_003C8B40[];
extern char D_003C8B80[];
extern char D_003F6D60[];

s32 script_setFunctionArg(void *ctx, u32 *args)
{
    char tmp[0x60];
    Mgr *m;
    VEntry *e;
    s32 which;
    s32 r;
    s32 v;

    if (args[0] >> 2 != 2) {
        debug_print(4, D_003C8B40);
        return -1;
    }
    which = args[1];
    v = args[2];
    if ((u32)which >= 4) {
        debug_print(4, D_003C8B80);
        return -1;
    }
    FUN_001488f8(tmp, v, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, D_003F6D60);
    if (!D_003F81D0)
        string_manager_create();
    m = D_003F81D0;
    e = &m->vt[6];
    return e->fn((char *)m + e->delta, which, tmp) ? 0 : -1;
}
