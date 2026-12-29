/* FUN_00254c40: teste de alcance entre dois objetos (distancia 2D contra o raio, minimo 12),
 * ou delega a FUN_002542d8 quando o outro nao tem a flag 8. Nomes sao hipoteses. */
#include "../include/common.h"

typedef struct V2 { f32 x, y; } V2;

typedef struct Obj { char *vt; } Obj;
typedef struct { s16 delta; s16 index; s32 (*fn)(void *); } VInt;
typedef struct { s16 delta; s16 index; V2 *(*fn)(void *); } VVec;
typedef struct { s16 delta; s16 index; f32 (*fn)(void *); } VFlt;

extern s32 FUN_002542d8(Obj *, Obj *);

static inline s32 vint(Obj *o, s32 off) {
    VInt *e = (VInt *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline V2 *vvec(Obj *o, s32 off) {
    VVec *e = (VVec *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline f32 vflt(Obj *o, s32 off) {
    VFlt *e = (VFlt *)(o->vt + off);

    return e->fn((char *)o + e->delta);
}

static inline f32 fmax_(f32 a, f32 b) {
    f32 r;

#if defined(__mips__)
#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? b : a;
#endif
#else
    r = a > b ? a : b;
#endif
    return r;
}

s32 FUN_00254c40(Obj *self, Obj *other) {
    if (vint(other, 0x20)) {
        if (vint(other, 0x88) & 8) {
            V2 *p = vvec(self, 8);
            V2 *q = vvec(other, 0x40);
            f32 dx = p->x - q->x;
            f32 dy = p->y - q->y;
            f32 d = dx * dx + dy * dy;
            f32 r = fmax_(12.0f, vflt(self, 0x28));

            if (d <= r * r) {
                return 1;
            }
        } else {
            return FUN_002542d8(self, other);
        }
    }
    return 0;
}
