#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { void *p; } Handle;

typedef struct {
    Handle h;
    u32 color;
    s32 f8;
    s32 fc;
    f32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    f32 alpha;
    s32 f24;
    f32 f28;
    s32 f2c;
    void *vt;
} Self;

extern char D_003B8EC8[];
extern char D_003DA3E8[];
extern void handle_set(Handle *, void *);
extern f64 lib_fptodp(f32);
extern void debug_print(s32, const char *, ...);

Self *Power_GlowOscillator_construct(Self *self, void *obj, u32 color, s32 a3, s32 t0, s32 t1, s32 t2, f32 time)
{
    f32 lim;

    self->h.p = 0;
    self->vt = D_003B8EC8;
    handle_set(&self->h, obj);
    asm("" : "=r"(a3), "=r"(t1), "=r"(t2) : "0"(a3), "1"(t1), "2"(t2));
    self->f8 = a3;
    self->fc = t0;
    self->color = color;
    self->f14 = t1;
    self->f10 = time;
    self->f18 = t2;
    self->f1c = 0;
    self->alpha = (f32)((color >> 24) & 0xff);
    self->f28 = 0.0f;
    self->f2c = 0;
    self->f24 = self->f18;
    lim = self->f28;
    if (time < lim) {
        debug_print(0x1000, D_003DA3E8, lib_fptodp(time));
        self->f10 = lim;
    }
    return self;
}
