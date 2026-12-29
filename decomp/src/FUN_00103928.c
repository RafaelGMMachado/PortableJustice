/* FUN_00103928: comando de script com 4 argumentos: cria ou atualiza o objeto (tempo em minutos:segundos) e devolve seu id. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s16 d;
    s16 i;
    void *f;
} VE;

typedef struct {
    char pad[0x52C];
    s32 id;       /* 0x52C */
    char pad530[0x64C - 0x530];
    char *vtbl;   /* 0x64C */
} Obj;

typedef struct {
    char raw[0x110];
} Tmp;

typedef void (*SetFn)(void *, char *);

extern void debug_print(s32 level, char *fmt, ...);
extern void FUN_0019d198(Tmp *tmp, void *ctx, s32 value);
extern char *FUN_0019d248(Tmp *tmp);
extern Obj *FUN_001712d8(void *mgr, char *name);
extern Obj *FUN_0016ff30(s32 time, char *name, s32 v);
extern void FUN_0016ba78(Obj *o, f32 v);
extern void FUN_0016fe68(Obj *o, s32 time, s32 v);
extern void FUN_0016b8c8(Obj *o, char *name);

extern char D_003C82A8[];
extern char D_003C8430[];
extern void *D_003F7AE0;

static inline void set_extra(Obj *o, Tmp *t) {
    VE *e = (VE *)(o->vtbl + 0x68);
    char *self = (char *)o + e->d;

    ((SetFn)e->f)(self, FUN_0019d248(t));
}

s32 script_timerMsg(void *ctx, u32 *args) {
    Tmp name;
    Tmp extra;
    s32 min;
    s32 sec;
    Obj *o;

    if (args[0] >> 2 != 4) {
        debug_print(4, D_003C8430);
        return -1;
    }
    min = args[1];
    sec = args[2];
    FUN_0019d198(&name, ctx, args[3]);
    FUN_0019d198(&extra, ctx, args[4]);
    o = FUN_001712d8(D_003F7AE0, D_003C82A8);
    if (!o) {
        o = FUN_0016ff30(min * 60 + sec, FUN_0019d248(&name), 0);
        set_extra(o, &extra);
        FUN_0016ba78(o, -1.0f);
        if (!o) {
            return -1;
        }
    } else {
        FUN_0016ba78(o, -1.0f);
        if (min >= 0 || sec >= 0) {
            FUN_0016fe68(o, min * 60 + sec, 1);
        }
        if (*FUN_0019d248(&name)) {
            FUN_0016b8c8(o, FUN_0019d248(&name));
        }
        if (*FUN_0019d248(&extra)) {
            set_extra(o, &extra);
        }
    }
    return o->id;
}
