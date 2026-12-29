/* Comando de script: configura o evento de um objeto (nome, tipo e dois textos) e valida o tipo do objeto. */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct {
    s16 delta;
    s16 pad;
    void *(*fn)(void *self);
} VEntry;

typedef struct {
    char pad[0x64C];
    /* 0x64C */ VEntry *vt;
} Obj;

typedef struct {
    char raw[0x110];
} Tmp;

typedef struct {
    char raw[0x101];
} Str;

extern void debug_print(s32 level, char *fmt, ...);
extern void FUN_0019d198(Tmp *tmp, void *ctx, s32 value);
extern char *FUN_0019d248(Tmp *tmp);
extern Obj *FUN_00171380(void *mgr, s32 id);
extern s32 FUN_00164bb0(char *name);
extern void FUN_00164d40(s32 v);
extern void *FUN_0016ccd8(Obj *o, s32 v);
extern void hud_queue_remove(Obj *o, s32 v);
extern s32 FUN_0016ca28(Obj *o, s32 a, char *b, void *c, char *d);
extern void FUN_001044b0(void);
extern char D_003C89F0[];
extern char D_003C8A28[];
extern char D_003C8A50[];
extern char D_003C8AE8[];
extern char D_003C8288[];
extern char D_003F6D58[];
extern void *D_003F7AE0;

static inline void *otype(Obj *o)
{
    VEntry *e = &o->vt[2];

    return e->fn((char *)o + e->delta);
}

s32 script_pauseMsgAddBtn(void *ctx, u32 *args)
{
    Tmp t1;
    Tmp t2;
    Tmp t3;
    s32 id;
    Obj *o;
    s32 k;
    char *a;

    if (args[0] >> 2 != 4) {
        debug_print(4, D_003C89F0);
        return -1;
    }
    id = args[1];
    FUN_0019d198(&t1, ctx, args[2]);
    FUN_0019d198(&t2, ctx, args[3]);
    FUN_0019d198(&t3, ctx, args[4]);
    o = FUN_00171380(D_003F7AE0, id);
    if (!o) {
        debug_print(4, D_003C8A28, id);
        return -1;
    }
    k = FUN_00164bb0(FUN_0019d248(&t1));
    FUN_00164d40(k);
    if (k == -1) {
        debug_print(4, D_003C8A50, BYREF_ARG(*(Str *)&t1));
        return -1;
    }
    if (otype(o) != (void *)D_003C8288) {
        debug_print(4, D_003C8AE8, id, otype(o) ? otype(o) : (void *)D_003F6D58);
        return -1;
    }
    if (FUN_0016ccd8(o, 0) != (void *)FUN_001044b0)
        hud_queue_remove(o, 0);
    a = FUN_0019d248(&t2);
    FUN_0016ca28(o, k, a, (void *)FUN_001044b0, FUN_0019d248(&t3));
    return id;
}
