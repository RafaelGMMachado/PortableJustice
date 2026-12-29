#include "../include/common.h"

typedef struct { s16 d; s16 pad; void *(*f)(void *self); } VE;
typedef struct { f32 x, y, z; } V3;
typedef struct { s32 x, y, z; } IV3;
typedef struct { f32 w[3]; } Rec;
typedef struct Obj {
    u8 *vtbl;
    u8 pad004[0xF4 - 4];
    f32 fF4;
    f32 fF8;
    u8 pad0FC[0x104 - 0xFC];
    u8 m104[0x190 - 0x104];
    u8 m190[0x1A0 - 0x190];
    IV3 v1A0;
    u8 m1AC[0x1BC - 0x1AC];
    f32 f1BC;
    f32 f1C0;
    f32 f1C4;
    f32 f1C8;
    f32 f1CC;
    f32 f1D0;
    u8 pad1D4[0x228 - 0x1D4];
    s32 f228;
    u8 pad22C[4];
    f32 f230;
    f32 f234;
} Obj;

#define VENT(o, off) ((VE *)(*(u8 **)(o) + (off)))

typedef struct { s16 d; s16 pad; u64 (*f)(void *self); } VEU;
static inline f32 fsub(f32 a, f32 b) { return b - a; }

static inline void *vc(void *o, s32 off)
{
    VE *e = VENT(o, off);
    return e->f((u8 *)o + e->d);
}

#ifdef __mips__
extern void FUN_0017d850(void *clip, void *id, s32 *x0, s32 *y0, s32 *z0, s32 *x1, s32 *y1, s32 *z1);
#else
extern void FUN_0017d850(void *clip, s64 mask, s32 *x0, s32 *y0, s32 *z0, s32 *x1, s32 *y1, s32 *z1);
#endif
extern void FUN_001094a0(void *m, f32 sx, f32 sy, f32 x, f32 y, f32 z);
extern f32 FUN_00188c88(Obj *self);
extern void FUN_00143a00(void *q, void *m);
extern void FUN_00142bb0(void *q);
extern void FUN_00109330(void *m);

typedef void (*RecFn)(Rec *out, void *self);

void FUN_0029e7b0(Obj *self, s32 flags)
{
    s32 x0, y0, z0, x1, y1, z1;
    Rec rec;
    f32 range = 2.0f;
    void *clip;
    u64 bits;
    f32 k;
    f32 t;

    clip = vc(vc(self, 0x138), 0x10);
#ifdef __mips__
    FUN_0017d850(clip, vc(vc(self, 0x138), 0x30), &x0, &y0, &z0, &x1, &y1, &z1);
#else
    {
        void *o = vc(self, 0x138);
        VEU *e = (VEU *)VENT(o, 0x30);

        FUN_0017d850(clip, e->f((u8 *)o + e->d), &x0, &y0, &z0, &x1, &y1, &z1);
    }
#endif
    k = self->f234;
    FUN_001094a0(self->m190, 1.0f, 1.0f, fsub(x0 * k, x1 * k), fsub(y0 * k, y1 * k), fsub(z0 * k, z1 * k));
    self->v1A0 = *(IV3 *)vc(self, 0x8);
    self->f1BC = self->fF4 * (1.0f / 60.0f);
    self->f1C0 = self->fF8 * (1.0f / 60.0f);
    {
        void *o = vc(self, 0x118);
        VE *e = VENT(o, 0x28);
        ((RecFn)e->f)(&rec, (u8 *)o + e->d);
    }
    self->f1C4 = rec.w[2] * (1.0f / 60.0f);
    if (flags & 0x10) {
        range = 20.0f;
    }
    if (flags & 0x200) {
        range = 20.0f;
    }
    if (flags & 0x80000) {
        self->f1C8 = 0.0f;
        self->f1D0 = 150.0f;
        self->f1CC = 0.0f;
    } else {
        self->f1C8 = (FUN_00188c88(self) * 2.0f - 1.0f) * range;
        self->f1CC = (FUN_00188c88(self) * 2.0f - 1.0f) * range;
        self->f1D0 = (FUN_00188c88(self) * 2.0f - 1.0f) * range;
    }
    self->f228 = -1;
    {
        void *o = vc(self, 0x138);
        VEU *e = (VEU *)VENT(o, 0x30);
        bits = e->f((u8 *)o + e->d);
    }
    while (bits != 0) {
        bits >>= 1;
        self->f228++;
    }
    FUN_00143a00(self->m1AC, self->m104);
    FUN_00142bb0(self->m1AC);
    FUN_00109330(self->m190);
    self->f230 = (flags & 0x400) ? -0.1f : -0.4f;
    if (flags & 0x800) {
        *(f32 *)(self->m190 + 4) = 0.0f;
        *(f32 *)(self->m190 + 8) = 0.0f;
        *(f32 *)(self->m190 + 0xC) = 0.0f;
    }
}
