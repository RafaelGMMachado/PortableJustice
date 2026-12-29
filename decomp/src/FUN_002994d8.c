/* FUN_002994d8: registra um feixe entre dois pontos na primeira vaga livre do gerente.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;

typedef struct Beam {
    void *fx;           /* 0x00 */
    V3 a;               /* 0x04 */
    V3 b;               /* 0x10 */
    s32 arg;            /* 0x1C */
    Handle owner;       /* 0x20 */
} Beam;

typedef struct Mgr {
    char pad0[0x5C];
    s32 count;          /* 0x5C */
    char pad60[0x194];
    Beam *slot[60];     /* 0x1F4 */
} Mgr;

extern Mgr *FUN_00296300(void);
extern Beam *FUN_0017c778(s32);
extern void handle_set(Handle *, void *);
extern Obj *handle_target(Handle *);
#ifdef __mips__
extern void *FUN_0018eb40(V3 *, V3 *, f32, s32, s32, u32, f32);
#else
extern void *FUN_0018eb40(V3 *, V3 *, s32, s32, u32, f32, f32);
#endif

static inline V3 *getpos(void *o) {
    VEnt *e = &((Obj *)o)->vt[1];
    return ((V3 * (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3set(V3 *o, f32 x, f32 y, f32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void v3inc(V3 *o, V3 *a) {
    o->x += a->x;
    o->y += a->y;
    o->z += a->z;
}

static inline void handle_init(Handle *h, void *obj) {
    h->p = 0;
    handle_set(h, obj);
}

static inline void beam_init(Beam *p) {
    v3set(&p->a, 0.0f, 0.0f, 0.0f);
    v3set(&p->b, 0.0f, 0.0f, 0.0f);
    handle_init(&p->owner, 0);
}

static inline void beam_set(Beam *p, V3 *a, V3 *b, s32 arg, void *owner) {
    p->a = *a;
    p->b = *b;
    asm("" : "+m"(p->b));
    p->arg = arg;
    handle_set(&p->owner, owner);
}

static inline void beam_start(Beam *p, V3 *pa, V3 *pb) {
    void *o = p->owner.p;
    V3 a = *pa;
    V3 b = *pb;

    if (o != 0) {
        v3inc(&a, getpos(handle_target(&p->owner)));
        v3inc(&b, getpos(handle_target(&p->owner)));
    }
#ifdef __mips__
    p->fx = FUN_0018eb40(&a, &b, 65.0f, 0xC8, 8, 0xC87864FF, 0.5f);
#else
    p->fx = FUN_0018eb40(&a, &b, 0xC8, 8, 0xC87864FF, 65.0f, 0.5f);
#endif
}

void FUN_002994d8(V3 *a, V3 *b, s32 arg) {
    Mgr *m = FUN_00296300();
    s32 i;

    for (i = 0; i < 60; i++) {
        if (m->slot[i] == 0) {
            Beam *p = FUN_0017c778(sizeof(Beam));

            beam_init(p);
            beam_set(p, a, b, arg, 0);
            beam_start(p, a, b);
            m->slot[i] = p;
            m->count++;
            return;
        }
    }
}
