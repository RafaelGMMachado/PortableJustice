#include "../include/common.h"

/* entrada de vtable do g++ 2.95 */
typedef struct VEnt { s16 d; s16 pad; void *f; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct { void *p; } Handle;

extern void FUN_00393d30(Handle *h, s32 id);
extern Obj *FUN_00393d48(Handle *h);

static inline void handle_open(Handle *h, s32 id) {
    h->p = 0;
    FUN_00393d30(h, id);
}

static inline Obj *vget(Obj *o, s32 n) {
    VEnt *e = &o->vt[n];
    return ((Obj *(*)(void *))e->f)((char *)o + e->d);
}

static inline f32 vgetf(Obj *o, s32 n) {
    VEnt *e = &o->vt[n];
    return ((f32 (*)(void *))e->f)((char *)o + e->d);
}

static inline s32 *imax(s32 *a, s32 *b) { return *a < *b ? b : a; }

/* Comando de script: vida do ator em porcentagem (nomes sao hipoteses). */
s32 FUN_00261600(void *ctx, s32 *args) {
    Handle h;
    s32 pct;
    s32 lo;
    s32 r;

    handle_open(&h, args[1]);
    r = 0;
    if (h.p != 0) {
        f32 cur = vgetf(vget(FUN_00393d48(&h), 41), 11);

        pct = (s32)(cur / vgetf(vget(FUN_00393d48(&h), 41), 9) * 100.0f);
        lo = 0;
        r = *imax(&pct, &lo);
    }
    return r;
}
