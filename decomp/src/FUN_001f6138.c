/* FUN_001f6138: operator= de Power::GlowOscillator: troca o objeto do handle e copia os campos.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { void *p; } Handle;

typedef struct {
    Handle h;            /* 0x00 */
    u32 color;           /* 0x04 */
    s32 f8;
    s32 fc;
    f32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    f32 alpha;           /* 0x20 */
    s32 f24;
    f32 f28;
    s32 f2c;
} Self;

extern void handle_set(Handle *, void *);
extern void *handle_target(Handle *);

Self *FUN_001f6138(Self *self, Self *src)
{
    handle_set(&self->h, handle_target(&src->h));
    self->color = src->color;
    self->f8 = src->f8;
    self->fc = src->fc;
    self->f10 = src->f10;
    self->f14 = src->f14;
    self->f18 = src->f18;
    self->f1c = src->f1c;
    self->alpha = src->alpha;
    self->f24 = src->f24;
    self->f28 = src->f28;
    self->f2c = src->f2c;
    return self;
}
