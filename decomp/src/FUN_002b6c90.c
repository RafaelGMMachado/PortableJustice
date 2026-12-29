/* Atualiza a velocidade do objeto (queda, repouso e atrito) e a soma a posicao; devolve se ele
 * estava em movimento. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VEnt { s16 d; s16 i; void *f; } VEnt;
typedef struct { VEnt *vt; } Obj;

typedef struct Self {
    VEnt *vt;
    V3 vel;       /* 0x04 */
    f32 gravity;  /* 0x10 */
} Self;

typedef struct Body {
    Obj *owner;
    s32 pad4;
    V3 pos;       /* 0x08 */
} Body;

typedef void *(*PtrFn)(void *);
typedef s32 (*IntFn)(void *);

extern s64 actor_get_flags(void *);

static inline void *vptr(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((PtrFn)e->f)((char *)o + e->d);
}

static inline s32 vint(void *o, s32 i) {
    VEnt *e = &((Obj *)o)->vt[i];
    return ((IntFn)e->f)((char *)o + e->d);
}

static inline s32 get_flags(Obj *o) {
    return vint(vptr(vptr(o, 36), 7), 8);
}

static inline void v3_set(V3 *r, f32 x, f32 y, f32 z) {
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void v3_addeq(V3 *a, V3 *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

s32 StandardExternalForce_v2(Self *self, Body *body) {
    s32 moving = 0;
    Obj *o = body->owner;
    V3 t;

    if (self->vel.x != 0.0f || self->vel.y != 0.0f || self->vel.z != 0.0f)
        moving = 1;
    if ((get_flags(o) & 2) || vint(vptr(o, 38), 10)) {
        v3_set(&t, self->vel.x, self->vel.y, 0.0f);
        self->vel = t;
    } else if ((vint(self, 11) & 2) && !vint(vptr(o, 38), 9)
               && self->vel.x * self->vel.x + self->vel.y * self->vel.y < 0.01f) {
        v3_set(&t, 0.0f, 0.0f, 0.0f);
        self->vel = t;
    } else {
        v3_set(&t, 0.0f, 0.0f, self->gravity);
        v3_addeq(&self->vel, &t);
    }
    if ((get_flags(o) & 2) && (self->vel.x != 0.0f || self->vel.y != 0.0f)) {
        if (actor_get_flags(o) & 0x800000) {
            self->vel.x *= 0.995f;
            self->vel.y *= 0.995f;
        } else {
            self->vel.x *= 0.96f;
            self->vel.y *= 0.96f;
        }
        if (self->vel.x * self->vel.x + self->vel.y * self->vel.y < 4.0f) {
            self->vel.x = 0.0f;
            self->vel.y = 0.0f;
        }
    }
    v3_addeq(&body->pos, &self->vel);
    return moving;
}
