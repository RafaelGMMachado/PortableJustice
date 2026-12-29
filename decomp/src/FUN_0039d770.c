/* FUN_0039d770 (casou 51/51): construtor de efeito (base FUN_0011b358): dois handles, vetores zerados e raio ao quadrado. */
#include "../include/function_names.h"
typedef int s32;
typedef float f32;

typedef struct {
    s32 id;
} Handle;

typedef struct {
    s32 a, b, c;
} V3i;

typedef struct {
    f32 x, y, z;
} V3f;

typedef struct {
    char pad0[8];
    void *vtbl;    /* 0x08 */
    Handle h1;     /* 0x0C */
    Handle h2;     /* 0x10 */
    f32 radiusSq;  /* 0x14 */
    s32 pad18;
    s32 f1C;       /* 0x1C */
    V3i v20;       /* 0x20 */
    V3i v2C;       /* 0x2C */
    V3f v38;       /* 0x38 */
} Obj;

extern void Effect_construct(Obj *self, void *name);
extern void handle_set(Handle *h, void *src);
extern char D_003C6778[];

static inline void handle_init(Handle *h, void *src) {
    h->id = 0;
    handle_set(h, src);
}

static inline void v3i_clear(V3i *v) {
    v->a = 0;
    v->b = 0;
    v->c = 0;
}

static inline void v3f_set(V3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline f32 square_from(V3f *v, f32 r) {
    f32 t = v->y;

    if (t <= r) {
        t = r * r;
    } else {
        t = -1.0f;
    }
    return t;
}

Obj *EffectLaserVision_construct(Obj *self, void *first, void *second, f32 radius) {
    Effect_construct(self, second);
    self->vtbl = D_003C6778;
    handle_init(&self->h1, first);
    handle_init(&self->h2, second);
    self->f1C = 0;
    v3i_clear(&self->v20);
    v3i_clear(&self->v2C);
    v3f_set(&self->v38, 0.0f, 0.0f, 0.0f);
    self->radiusSq = square_from(&self->v38, radius);
    return self;
}
