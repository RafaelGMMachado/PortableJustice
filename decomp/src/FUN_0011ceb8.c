/* FUN_0011ceb8: avisa o dono (se o bit 0x100000 nao estiver ligado) e manda a cor RGBA montada a parte. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef int s64 __attribute__((mode(DI)));

typedef struct VE { s16 delta; s16 pad; void *(*fn)(); } VE;
typedef struct Any { VE *vt; } Any;
typedef struct Self {
    u8 p0[4];
    s32 handle;
    u8 p8[0x40];
    s32 r;
    s32 g;
    s32 b;
    s32 a;
    s16 id;
} Self;

extern void *handle_target(s32 *);
extern s64 actor_get_flags(void *);

static inline void tell(Any *o, s16 id) {
    VE *e = &o->vt[4];
    ((void (*)(void *, s16))e->fn)((char *)o + e->delta, id);
}

static inline Any *part(Any *o) {
    VE *e = &o->vt[39];
    return e->fn((char *)o + e->delta);
}

static inline void set_color(Any *o, s32 c) {
    VE *e = &o->vt[11];
    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, c);
}

void EffectFrozen_v1(Self *self)
{
    if (!(actor_get_flags(handle_target(&self->handle)) & 0x100000))
        tell(handle_target(&self->handle), self->id);
    set_color(part(handle_target(&self->handle)), self->r | (self->g << 8) | (self->b << 16) | (self->a << 24));
}
