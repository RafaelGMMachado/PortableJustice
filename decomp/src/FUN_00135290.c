/* EffectGlanternLift: ao terminar, avisa o alvo (tipo 2) ou volta a cor dele, mantendo o alfa.
 * Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct VEnt { s16 delta; s16 index; void *(*fn)(); } VEnt;
typedef struct Any { VEnt *vt; } Any;
typedef struct Sub { char pad0[0x30]; VEnt *vt; } Sub;
typedef struct Target { char pad0[0x830]; Sub *sub; } Target;
typedef struct Self {
    char pad0[4];
    s32 handle;     /* 0x4 */
    char pad8[4];
    s32 flags;      /* 0xC */
} Self;

extern void *handle_target(s32 *);

static inline Any *part(Any *o)
{
    VEnt *e = &o->vt[39];

    return e->fn((char *)o + e->delta);
}

static inline u32 get_color(Any *o)
{
    VEnt *e = &o->vt[10];

    return ((u32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void set_color(Any *o, u32 c)
{
    VEnt *e = &o->vt[11];

    ((void (*)(void *, u32))e->fn)((char *)o + e->delta, c);
}

static inline void sub_stop(Sub *s)
{
    VEnt *e = &s->vt[2];

    ((void (*)(void *))e->fn)((char *)s + e->delta);
}

static inline u32 com_alfa(u32 c, u32 a) { return (a << 24) | c; }

void EffectGlanternLift_v1(Self *self)
{
    if (self->flags & 2) {
        if (!(self->flags & 0x10))
            sub_stop(((Target *)handle_target(&self->handle))->sub);
    } else if (self->flags & 0xC) {
        u32 c = get_color(part(handle_target(&self->handle)));

        set_color(part(handle_target(&self->handle)), com_alfa(0xC3E0C, c >> 24));
    }
}
