/* FUN_002f4468: leva o objeto de volta ao ponto D_006CCAA0; se ficar parado ou demorar
 * demais, teleporta para la. Nomes e layout sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
typedef struct VE { s16 d; s16 i; void *f; } VE;

typedef struct Obj {
    VE *vt;                 /* 0x000 */
    char p4[0x490];
    s32 elapsed;            /* 0x494 */
    char p498[0x80];
    V3 last;                /* 0x518 */
    s32 stuck;              /* 0x524 */
} Obj;

typedef V3 *(*PosFn)(void *);
typedef void (*SetPosFn)(void *, V3 *);

extern void FUN_002cb748(Obj *self, V3 *dir);
extern void FUN_002f46c0(Obj *self);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern f32 sqrtf(f32);
extern V3 D_006CCA80;
extern V3 D_006CCA90;
extern V3 D_006CCAA0;

#define VENT(o, n) (&(o)->vt[n])
#define THIS(o, e) ((char *)(o) + (e)->d)

static inline V3 *get_pos(Obj *o) {
    VE *e = VENT(o, 1);
    return ((PosFn)e->f)(THIS(o, e));
}

static inline void v3_set(V3 *o, f32 x, f32 y, f32 z) {
    o->x = x;
    o->y = y;
    o->z = z;
}

static inline void v3_sub2d(V3 *o, const V3 *a, const V3 *b) {
    v3_set(o, a->x - b->x, a->y - b->y, 0.0f);
}

static inline void v3_sub(V3 *o, const V3 *a, const V3 *b) {
    v3_set(o, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline f32 v3_len(const V3 *v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline s32 passed(s32 t, s32 limit) {
    return limit < t;
}

void FUN_002f4468(Obj *self) {
    V3 d;
    V3 back;

    if (get_pos(self)->x > 0.0f) {
        if (get_pos(self)->y > 0.0f) {
            FUN_002cb748(self, &D_006CCA80);
        } else {
            FUN_002cb748(self, &D_006CCA90);
        }
    } else {
        FUN_002cb748(self, &D_006CCAA0);
    }
    v3_sub2d(&d, get_pos(self), &D_006CCAA0);
    if (d.x * d.x + d.y * d.y < 260.0f) {
        FUN_002f46c0(self);
        return;
    }
    self->stuck++;
    if (passed(self->stuck, 90)) {
        self->stuck = 0;
        v3_sub(&back, &self->last, get_pos(self));
        if (v3_len(&back) < 12.0f) {
            FUN_00188fd0(self, actor_get_flags(self) | 0x200);
        } else {
            self->last = *get_pos(self);
        }
    }
    if (passed(self->elapsed, 900)) {
        VE *e = VENT(self, 2);
        ((SetPosFn)e->f)(THIS(self, e), &D_006CCAA0);
        FUN_002f46c0(self);
    }
}
