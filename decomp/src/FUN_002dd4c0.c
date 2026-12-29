#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct V3 { f32 x, y, z; } V3;
typedef struct Slot { s16 delta; s16 index; void *fn; } Slot;
typedef struct Handle { Slot *vt; } Handle;
typedef struct Panel { char pad0[0x60]; s32 i60; s32 i64; } Panel;

typedef struct Obj {
    Slot *vt;
    char pad4[0x48C];
    s32 frame;
    char pad494[8];
    s32 i49C;
    s32 i4A0;
    s32 type;
    char pad4A8[8];
    s32 i4B0;
    f32 f4B4;
    s32 i4B8;
    f32 f4BC;
    f32 f4C0;
    f32 f4C4;
    s32 i4C8;
    char pad4CC[0x24];
    s32 i4F0;
    char pad4F4[0x10];
    void *p504;
    s32 i508;
    Panel *panel;
    Handle *target;
    char pad514[0x4D0];
    char x9E4[4];
} Obj;

typedef struct Word { s32 v; } Word;
extern Word D_003F736C;
asm(".extern D_003F736C, 16");
extern char D_003E7880[];
extern char D_003E7910[];
extern char D_003E79A8[];
extern V3 D_006CBE20;

extern void FUN_002cb4d0(Obj *self);
extern void FUN_002cb100(Obj *self, char *name);
extern void FUN_001a5b60(void *p, Obj *self);
extern void FUN_001a5a88(char *a, char *b, Obj *self, f32 v);
extern void FUN_002cb640(Obj *self, V3 *v, f32 f);
extern void FUN_00155c80(V3 *pos, f32 scale, void *e1, void *e2, void *e3, s32 quiet);
extern void FUN_00182110(Handle *o);
extern void *FUN_0017b380(s32 n);
extern void *boss_PortalBall_construct(void *mem, V3 *pos);
extern void FUN_002cc230(Obj *self, s32 a);
extern void FUN_002da5e8(Obj *self);
extern s32 FUN_002ca670(Obj *self);
extern void FUN_002da700(Obj *self);

#define SLOT(o, off) ((Slot *)((u8 *)(o)->vt + (off)))
#define VFN(o, off, type) ((type)SLOT(o, off)->fn)
#define VTHIS(o, off) ((void *)((u8 *)(o) + SLOT(o, off)->delta))

static inline f32 ratio(s32 a, s32 b) { return (f32)a / (f32)b; }
static inline f32 lerp(f32 a, f32 b, f32 t) { return (1.0f - t) * a + t * b; }
static inline void v3_set(V3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

static inline s32 past(const Obj *self, s32 n) { return self->frame > n; }

static inline s32 later(const s32 *a, const s32 *b) { return *a > *b; }
static inline f32 rratio(const s32 *a, const s32 *b) { return (f32)*a / (f32)*b; }

static inline Handle *get_handle(Obj *self)
{
    return VFN(self, 0x148, Handle *(*)(void *))(VTHIS(self, 0x148));
}

void FUN_002dd4c0(Obj *self)
{
    s32 dur = 170;

    if (!later(&self->frame, &dur)) {
        f32 t = rratio(&self->frame, &dur);
        f32 s1 = self->f4C0 * 1.4f;
        f32 s0 = self->f4BC * 1.4f;
        f32 s2 = self->f4C4 * 1.4f;
        s32 pct = (s32)(t * 100.0f);

        if (self->type == 4) {
            self->i4C8 = pct;
        } else {
            VFN(self, 0x80, void (*)(void *, f32))(VTHIS(self, 0x80), lerp(self->f4BC, s0, t));
            VFN(self, 0x40, void (*)(void *, f32))(VTHIS(self, 0x40), lerp(self->f4C4, s2, t));
            VFN(self, 0x30, void (*)(void *, f32))(VTHIS(self, 0x30), lerp(self->f4C0, s1, t));
        }
    }
    if (self->frame == 170) {
        Handle *h = get_handle(self);
        Slot *m = SLOT(h, 0x50);
        void *hp = (u8 *)h + m->delta;
        Handle *other = get_handle(self);

        ((void (*)(void *, f32))m->fn)(hp, VFN(other, 0x48, f32 (*)(void *))(VTHIS(other, 0x48)));
        { Panel *p = self->panel; p->i64 = 1; p->i60 = D_003F736C.v; }
        FUN_002cb4d0(self);
        FUN_002cb100(self, D_003E7880);
        if (self->type == 2) {
            V3 v;

            self->i49C = 1;
            FUN_001a5b60(self->x9E4, self);
            FUN_001a5a88(D_003E7910, D_003E79A8, self, 1.0f);
            self->f4B4 = VFN(self, 0x38, f32 (*)(void *))(VTHIS(self, 0x38));
            v3_set(&v, 0.0f, 100.0f, 0.0f);
            FUN_002cb640(self, &v, 1000.0f);
            FUN_00155c80(&D_006CBE20, 100.0f, 0, 0, 0, 0);
            if (self->target) {
                V3 pos = *VFN(self->target, 8, V3 *(*)(void *))(VTHIS(self->target, 8));

                FUN_00155c80(&pos, 100.0f, 0, 0, 0, 0);
                FUN_00182110(self->target);
            }
            self->p504 = boss_PortalBall_construct(FUN_0017b380(0x198), &D_006CBE20);
        } else {
            self->i4F0 = 1;
        }
    }
    if (past(self, 170)) {
        if (self->type == 4) {
            self->i4B0 = 1;
            FUN_002cc230(self, 0);
            FUN_002da5e8(self);
        } else if (FUN_002ca670(self) || past(self, 600)) {
            FUN_002da700(self);
        }
    }
}
