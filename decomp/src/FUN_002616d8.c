#include "../include/function_names.h"
#include "../include/common.h"

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { void *p; } __attribute__((aligned(16))) Handle;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);
typedef struct V3 { f32 x, y, z; } V3;
typedef struct { void *p; } Ref;
typedef struct {
    Ref src;
    Ref tgt;
    union { s32 raw; f32 f; } amount;
    f32 fC;
    s32 f10;
    s32 v[3];
    s32 f20;
    s32 f24;
} Event;

extern void handle_set(Ref *h, void *o);
extern void FUN_00380f70(Event *ev, s32 mode);
extern char D_006C7400[];

static inline Obj *vget(Obj *o, s32 n) {
    VEnt *e = &o->vt[n];
    return ((Obj *(*)(void *))e->f)((char *)o + e->d);
}

static inline f32 vgetf(Obj *o, s32 n) {
    VEnt *e = &o->vt[n];
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline void vsetf(Obj *o, s32 n, f32 v) {
    VEnt *e = &o->vt[n];
    ((void (*)(void *, f32))e->f)((char *)o + e->d, v);
}

static inline void vpost(Obj *o, Event *ev) {
    VEnt *e = &o->vt[30];
    ((void (*)(void *, Event *))e->f)((char *)o + e->d, ev);
}

static inline void ref_init(Ref *h, void *o) {
    h->p = 0;
    handle_set(h, o);
}

static inline void event_init(Event *ev, void *src) {
    ref_init(&ev->src, src);
    ref_init(&ev->tgt, 0);
    ev->amount.raw = 0;
    ev->f10 = 0;
    ev->v[0] = 0;
    ev->v[1] = 0;
    ev->v[2] = 0;
    ev->f20 = 0;
}

/* Comando de script: leva a vida do ator a args[2] por cento, curando ou causando dano (nomes sao hipoteses). */
s32 FUN_002616d8(void *ctx, s32 *args) {
    Handle h;
    f32 pct;
    f32 cur;
    f32 want;

    h.p = 0;
    FUN_00393d30(&h, args[1]);
    pct = (f32)args[2] / 100.0f;
    if (pct > 1.0f) pct = 1.0f;
    if (pct < 0.0f) pct = 0.0f;
    if (h.p != 0) {
        cur = vgetf(vget(FUN_00393d48(&h), 41), 11);
        want = vgetf(vget(FUN_00393d48(&h), 41), 9) * pct;
        if (cur <= want) {
            vsetf(vget(FUN_00393d48(&h), 41), 10, want);
        } else {
            Event ev;
            Event *e = &ev;

            event_init(&ev, h.p ? h.p : D_006C7400);
            e->f24 = 1;
            e->f10 = 0x20;
            ev.fC = ev.amount.f = cur - want;
            vpost(FUN_00393d48(&h), e);
            FUN_00380f70(e, 2);
        }
    }
    return 1;
}
