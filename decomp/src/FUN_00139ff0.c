/* FUN_00139ff0: le a cor atual da parte e reenvia com o alfa de +0xC. Nomes sao hipoteses. */
#include "../include/function_names.h"
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct VE { s16 delta; s16 pad; void *(*fn)(); } VE;
typedef struct Any { VE *vt; } Any;
typedef struct Self {
    u8 p0[4];
    s32 handle;
    u8 p8[4];
    f32 alpha;
} Self;

extern void *handle_target(s32 *);

static inline Any *part(Any *o) {
    VE *e = &o->vt[39];
    return e->fn((char *)o + e->delta);
}

static inline s32 get_color(Any *o) {
    VE *e = &o->vt[10];
    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}

static inline void set_color(Any *o, s32 c) {
    VE *e = &o->vt[11];
    ((void (*)(void *, s32))e->fn)((char *)o + e->delta, c);
}

/* cor remontada por componentes, como o construtor Cor(r, g, b, a) do C++ (CODEGEN_MAP C299) */
static inline u32 cor_pack(u8 r, u8 g, u8 b, u32 a) { return r | (g << 8) | (b << 16) | (a << 24); }
static inline u32 cor_alfa(u32 c, u32 a) { return cor_pack(c, c >> 8, c >> 16, a); }

void EffectPortalSpawned_v1(Self *self)
{
    u32 c = get_color(part(handle_target(&self->handle)));

    set_color(part(handle_target(&self->handle)), cor_alfa(c, (s32)(self->alpha * 255.0f)));
}
