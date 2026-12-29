/* FUN_001938f0: (re)inicia a reproducao do recurso do handle entre dois instantes; devolve se deu certo. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s32 id;
} Handle;

typedef struct {
    s16 d;
    s16 i;
    void *f;
} VE;

typedef struct {
    VE *vtbl;
} Res;

typedef struct {
    f32 a, b, c;
} Entry; /* 12 bytes; a e b sao reiniciados com -1 */

typedef struct {
    u8 playing;   /* 0x00 */
    Handle res;   /* 0x04 */
    s32 f8;       /* 0x08 */
    s32 fC;
    s32 count;    /* 0x10 */
    s32 first;    /* 0x14 */
    s32 last;     /* 0x18 */
    Entry e[1];   /* 0x1C */
} Obj;

typedef struct {
    char pad0[0xC];
    u16 begin;
    u16 end;
    s32 frame;
    char pad14[0x40 - 0x14];
} Info;

typedef void *(*DataFn)(void *);
typedef f32 (*RateFn)(void *);

extern Res *handle_target(Handle *h);
extern void FUN_00196008(Res *r);
extern void FUN_00195fe8(Res *r);
extern s32 FUN_00192570(f32 t, void *data, s32 *a, s32 *b);
#ifdef __mips__
extern s32 FUN_00192c28(f32 rate, f32 t, s32 f8, s32 first, s32 last, u16 flags, u8 mode);
#else  /* no PC a ordem dos parâmetros é a da definição */
extern s32 FUN_00192c28(s32 f8, s32 first, s32 last, s16 flags, u8 mode, f32 rate, f32 t);
#define FUN_00192c28(rate, t, f8, first, last, flags, mode) FUN_00192c28(f8, first, last, flags, mode, rate, t)
#endif

static inline void *res_data(Res *r) {
    VE *e = &r->vtbl[1];

    return ((DataFn)e->f)((char *)r + e->d);
}

static inline f32 res_rate(Res *r) {
    VE *e = &r->vtbl[5];

    return ((RateFn)e->f)((char *)r + e->d);
}

s32 FUN_001938f0(Obj *self, void *data, f32 t, u16 flags, u8 mode) {
    Info info;
    s32 a = 0;
    s32 b = 0;
    void *d;
    s32 i;

    for (i = 0; i < self->count; i++) {
        self->e[i].a = -1.0f;
        self->e[i].b = -1.0f;
    }
    self->count = 0;
    FUN_00196008(handle_target(&self->res));
    d = res_data(handle_target(&self->res));
    self->first = FUN_00192570(res_rate(handle_target(&self->res)), d, &a, &b);
    info.begin = a;
    info.end = b;
    info.frame = self->first;
    self->last = FUN_00192570(t, data, &a, &b);
    if (FUN_00192c28(res_rate(handle_target(&self->res)), t, self->f8, self->first, self->last, flags, mode)) {
        self->playing = 1;
        return 1;
    }
    self->playing = 0;
    FUN_00195fe8(handle_target(&self->res));
    return 0;
}
