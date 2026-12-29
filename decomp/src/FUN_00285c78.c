#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;
typedef struct Obj { VEnt *vt; } Obj;
typedef struct Handle { void *p; } Handle;
typedef struct Msg { char b[0x30]; } Msg;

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

typedef struct Self {
    char pad0[0x14];
    s16 modo;           /* 0x14 */
} Self;

extern void lib_memset(void *, s32, s32);
extern void FUN_00140fb0(Msg *);
extern void FUN_00141bf0(Msg *, s32, s32);
extern void FUN_001427d0(V3 *, Msg *, void *);
extern s32 lib_fixunssfsi(f32);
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

static inline void v3set(V3 *o, f32 x, f32 y, f32 z) { o->x = x; o->y = y; o->z = z; }
static inline void v3inc(V3 *o, V3 *a) { o->x += a->x; o->y += a->y; o->z += a->z; }
static inline void v3mul(V3 *o, V3 *a, f32 k) { v3set(o, a->x * k, a->y * k, a->z * k); }
static inline void v3add(V3 *o, V3 *a, V3 *b) { v3set(o, a->x + b->x, a->y + b->y, a->z + b->z); }
static inline void v3sub(V3 *o, V3 *a, V3 *b) { v3set(o, a->x - b->x, a->y - b->y, a->z - b->z); }

static inline f32 rsqrtf(f32 sum) {
    u32 bits = *(u32 *) &sum;
    f32 var = (f32) bits;
    s32 k = lib_fixunssfsi(var * -0.5f + 1.5973587e9f);
    return *(f32 *) &k;
}

static inline void v3norm(V3 *out, V3 *v) {
    f32 s = rsqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
    *out = *v;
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

static inline void beam_start(Beam *p, V3 *pa, V3 *pb, V3 *a, V3 *b) {
    void *o = p->owner.p;

    *a = *pa;
    *b = *pb;
    if (o != 0) {
        v3inc(a, getpos(handle_target(&p->owner)));
        v3inc(b, getpos(handle_target(&p->owner)));
    }
#ifdef __mips__
    p->fx = FUN_0018eb40(a, b, 20.0f, 0x96, 8, 0xC87864FF, 0.5f);
#else
    p->fx = FUN_0018eb40(a, b, 0x96, 8, 0xC87864FF, 20.0f, 0.5f);
#endif
}

void ElectricArcEffect_v3(Self *self, V3 *pos, void *owner) {
    if (self->modo == 1) {
        Msg msg;
        V3 a;
        V3 b;
        V3 dir;
        s32 tipo;
        V3 tmp;
        V3 off;
        V3 off2;
        Mgr *m;
        s32 i;

        lib_memset(&msg, 0, 0x30);
        FUN_00140fb0(&msg);
        FUN_00141bf0(&msg, 2, 0x3FFF);
        v3set(&a, 0.0f, 0.0f, 0.0f);
        v3set(&b, 0.0f, 0.0f, 0.0f);
        v3set(&dir, 0.0f, 0.0f, 0.0f);
        FUN_001427d0(&dir, &msg, owner);
        v3norm(&tmp, &dir);
        tipo = 2;
        v3mul(&off, &dir, 25.0f);
        v3add(&tmp, pos, &off);
        a = tmp;
        v3mul(&off2, &dir, 25.0f);
        v3sub(&tmp, pos, &off2);
        b = tmp;
        m = FUN_00296300();
        for (i = 0; i < 60; i++) {
            if (m->slot[i] == 0) {
                Beam *p = FUN_0017c778(sizeof(Beam));

                beam_init(p);
                beam_set(p, &a, &b, tipo, 0);
                beam_start(p, &a, &b, &tmp, &off);
                m->slot[i] = p;
                m->count++;
                return;
            }
        }
    }
}
