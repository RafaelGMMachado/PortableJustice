/* FUN_002b8010: na primeira vez que o alvo passa, marca a flag nele e avisa o componente do
 * objeto do handle (se ele ainda nao esta ativo). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Obj Obj;
typedef struct Comp Comp;
typedef struct { s16 delta; s16 index; Comp *(*fn)(void *); } VComp;
typedef struct { s16 delta; s16 index; s32 (*fn)(void *); } VInt;
typedef struct { s16 delta; s16 index; void (*fn)(void *, Obj *, Obj *); } VSend;

struct Obj {
    char *vt;
    char pad4[8];
    s32 fC;
};
struct Comp {
    char *vt;
};

typedef struct Handle { Obj *p; } Handle;

typedef struct Self {
    s32 f0;
    Handle h;
    s32 done;
} Self;

extern Obj *handle_target(Handle *);
extern s64 actor_get_flags(Obj *);
extern void FUN_00188fd0(Obj *, s64);

static inline s32 hvalid(Handle *h) {
    s32 r = 0;

    if (h->p != 0) {
        r = h->p->fC != 0;
    }
    return r;
}

static inline Comp *get_comp(Obj *o) {
    VComp *e = (VComp *)(o->vt + 0x128);

    return e->fn((char *)o + e->delta);
}

static inline s32 comp_busy(Comp *c) {
    VInt *e = (VInt *)(c->vt + 0x38);

    return e->fn((char *)c + e->delta);
}

void StandardSlave_v7(Self *self, Obj *target) {
    if (hvalid(&self->h) && self->done == 0) {
        self->done = 1;
        if (!(actor_get_flags(target) & ((s64)0x8000 << 19))) {
            FUN_00188fd0(target, actor_get_flags(target) | 0x4000000);
        }
        if (!comp_busy(get_comp(handle_target(&self->h)))) {
            Comp *c = get_comp(handle_target(&self->h));
            VSend *e = (VSend *)(c->vt + 0x20);
            char *p = (char *)c + e->delta;

            e->fn(p, handle_target(&self->h), target);
        }
    }
}
