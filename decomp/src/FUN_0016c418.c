/* FUN_0016c418: escolhe o alvo mais proximo (no plano) entre os objetos com o nome dado,
 * a cada 60 quadros ou quando forcado, e calcula o angulo ate ele. Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F736C, 16");

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Handle { void *p; } Handle;
typedef struct VEnt { s16 delta; s16 index; void *fn; } VEnt;

typedef struct Obj {
    VEnt *vt;       /* 0x00 */
    char pad4[0x364];
    void *body;     /* 0x368 */
} Obj;

typedef struct Self {
    char pad0[0x768];
    char name[0x44]; /* 0x768 */
    Handle target;   /* 0x7AC */
    f32 angle;       /* 0x7B0 */
} Self;

typedef struct Players {
    char pad0[0x6C];
    Obj *current;   /* 0x6C */
} Players;

extern Players D_006C2D60;
extern Obj *D_006C2E84[];
extern s32 D_003F736C;

extern s32 FUN_001ccca8(s32);
extern u64 actor_get_flags(void *);
extern void handle_set(Handle *, void *);
extern void *handle_target(Handle *);
extern void FUN_00184030(char *name, Obj **out, s32 max);
extern s32 lib_fixunssfsi(f32);
extern f32 lib_atan2f(f32, f32);
extern s32 FUN_00181660(void *);

static inline V3 *vpos(Obj *o) {
    VEnt *e = &o->vt[1];

    return ((V3 *(*)(void *))e->fn)((char *)o + e->delta);
}

static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void v3_sub(V3 *r, V3 *a, V3 *b) {
    v3_set(r, a->x - b->x, a->y - b->y, a->z - b->z);
}

static inline void v3_scale(V3 *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

/* 1/sqrt(x) aproximado, pelos bits do float. */
static inline f32 invsqrt(f32 x) {
    union {
        f32 f;
        u32 u;
        s32 s;
    } in, out;

    in.f = x;
    out.s = lib_fixunssfsi((f32)in.u * -0.5f + 1.5973587e9f);
    return out.f;
}

static inline Obj *leader(void) {
    if (FUN_001ccca8(0) != 0 || D_006C2D60.current == 0 ||
        (actor_get_flags(D_006C2D60.current) & 0x800000)) {
        return D_006C2E84[0];
    }
    return D_006C2D60.current;
}

static inline void pick_nearest(Self *self, Obj *from) {
    Obj *list[64];
    s32 i;
    f32 best;

    handle_set(&self->target, 0);
    FUN_00184030(self->name, list, 64);
    if (from == 0) {
        return;
    }
    best = 1.0e8f;
    for (i = 0; list[i] != 0 && i < 64; i++) {
        if (!(actor_get_flags(list[i]) & 0x820000)) {
            V3 d;
            V3 *a = vpos(list[i]);
            f32 dsq;

            v3_sub(&d, a, vpos(from));
            dsq = d.x * d.x + d.y * d.y;
            if (dsq < best) {
                handle_set(&self->target, list[i]);
                best = dsq;
            }
        }
    }
}

void FUN_0016c418(Self *self, s32 force) {
    Obj *from;

    if (self->name[0] == 0) {
        return;
    }
    from = leader();
    if (from == 0) {
        return;
    }
    {
        s32 n = 60;

        if (force != 0 || D_003F736C % n == 0 || self->target.p == 0) {
            pick_nearest(self, from);
        }
    }
    {
        Handle *h = &self->target;

        if (h->p != 0) {
            Obj *o = handle_target(h);
            V3 *a = vpos(o);
            V3 dir;
            V3 n;
            V3 *p;

            v3_sub(&dir, a, vpos(from));
            p = &dir;
            v3_scale(p, invsqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z));
            n = *p;
            self->angle = lib_atan2f(dir.y, -dir.x) * 57.295776f;
            self->angle = self->angle - (f32)FUN_00181660(from->body) / 182.04445f;
        }
    }
}
