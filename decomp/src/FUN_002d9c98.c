#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
typedef int s64 __attribute__((mode(DI)));

typedef struct V3 { f32 x, y, z; } V3;
typedef struct { s16 delta; s16 pad; void *fn; } VEnt;
typedef struct { char *vt; } Obj;

typedef struct {
    char pad0[0x60];
    s32 f60;
    s32 f64;
} Aux;

typedef struct {
    char *vt;              /* 0x000 */
    char pad4[0x484];
    s32 state;             /* 0x488 */
    char pad48C[0x18];
    s32 mode;              /* 0x4A4 */
    s32 f4A8;              /* 0x4A8 */
    s32 f4AC;              /* 0x4AC */
    s32 f4B0;              /* 0x4B0 */
    char pad4B4[0x24];
    s32 anim;              /* 0x4D8 */
    char pad4DC[0x10];
    s32 f4EC;              /* 0x4EC */
    s32 f4F0;              /* 0x4F0 */
    s32 f4F4;              /* 0x4F4 */
    s32 f4F8;              /* 0x4F8 */
    s32 pad4FC;
    s32 f500;              /* 0x500 */
    char pad504[0x8];
    Aux *aux;              /* 0x50C */
    char pad510[0x490];
    char fx[4];            /* 0x9A0 */
} Self;

typedef struct {
    Self *self;
    f32 scale;
    s32 a;
    s32 b;
    s32 c;
    s16 d;
    s32 e;
} Msg;

extern struct { s32 n; } D_003F736C;
extern char D_003F9B40[];
extern char D_003E7680[], D_003E7690[], D_003E76A0[], D_003E76B0[], D_003E76C0[], D_003E76D0[], D_003E76E0[], D_003E76F0[];
extern char D_003E7700[], D_003E7710[], D_003E7720[], D_003E7730[], D_003E7740[], D_003E7750[], D_003E7760[];
extern char D_003E7770[], D_003E7780[], D_003E7790[], D_003E77A0[], D_003E77B0[], D_003E77C0[], D_003E77D0[], D_003E77E0[];
extern char D_003E77F0[], D_003E7800[], D_003E7810[], D_003E7820[], D_003E7830[], D_003E7840[], D_003E7850[];

extern void FUN_001a5bd0(char *fx);
extern void FUN_002ddf10(Self *self);
extern void FUN_00119268(char *s, s32 a, s32 b, s32 c);
extern void FUN_002da5e8(Self *self);
extern void FUN_002d9b10(Self *self, char *a1, s32 n, char *a3, char *t0, char *t1, char *t2, char *t3,
                         char *s0, char *s1, char *s2, char *s3, char *s4, char *s5, char *s6, char *s7, char *s8_);
extern s64 actor_get_flags(void *o);
extern void FUN_00188fd0(void *o, s64 flags);
extern void FUN_00258758(Self *self, Msg *m);
extern void FUN_002dd828(Self *self);
extern void FUN_002dec40(Self *self);
extern void FUN_002dd440(Self *self);
extern void *FUN_002ca6c8(Self *self);
extern void FUN_002cc2f0(Self *self);
extern void FUN_002dcc50(Self *self);
extern void FUN_002e1340(Aux *aux, s32 mode);
extern void FUN_002de5c8(Self *self);

#define VENT(o, off) ((VEnt *)((o)->vt + (off)))
#define THIS(o, e) ((char *)(o) + (e)->delta)

static inline Obj *sub(Self *self, s32 off)
{
    VEnt *e = VENT(self, off);
    return ((Obj *(*)(void *))e->fn)(THIS(self, e));
}

static inline f32 getf(Obj *o, s32 off)
{
    VEnt *e = VENT(o, off);
    return ((f32 (*)(void *))e->fn)(THIS(o, e));
}

static inline void msg_init(Msg *m, Self *self)
{
    m->self = self;
    m->scale = 1.0f;
    m->a = 0;
    m->b = 0;
    m->c = 0;
    m->d = 0;
    m->e = 0;
}

void FUN_002d9c98(Self *self)
{
    V3 v;
    Msg m;
    V3 pos;

    if (self->state != 9)
        FUN_001a5bd0(self->fx);
    FUN_002ddf10(self);
    {
        {
            Obj *o = sub(self, 0x118);
            VEnt *e = VENT(o, 0x28);
            v = ((V3 (*)(void *))e->fn)(THIS(o, e));
        }
        v.x = 0.0f;
        v.y = 0.0f;
        {
            Obj *o = sub(self, 0x118);
            VEnt *e = VENT(o, 0x30);
            ((void (*)(void *, Self *, V3 *))e->fn)(THIS(o, e), self, &v);
        }
    }
    if (self->anim == 0x2A) {
        FUN_00119268(D_003F9B40, 1, 0, 0x800);
        FUN_002da5e8(self);
        {
            Aux *x = self->aux;
            x->f64 = 1;
            x->f60 = D_003F736C.n;
        }
        self->f4B0 = 1;
        FUN_002d9b10(self, D_003E7680, 0, D_003E7690, D_003E76A0, D_003E76B0, D_003E76C0, D_003E76D0,
                     D_003E76E0, D_003E76F0, D_003E7700, D_003E7710, D_003E7720, D_003E7730, D_003E7740,
                     D_003E7750, D_003E7760);
        FUN_00188fd0(self, actor_get_flags(self) & ~(s64)0x200000);
        self->f500 = 0;
    }
    if (self->mode == 3) {
        if (self->f4F8) {
            f32 cur = getf(sub(self, 0x148), 0x58);
            if (cur < getf(sub(self, 0x148), 0x48) * 0.5f && !self->f4F4) {
                FUN_002d9b10(self, D_003E7770, 0, D_003E7780, D_003E7790, D_003E77A0, D_003E77B0, D_003E77C0,
                             D_003E77D0, D_003E77E0, D_003E77F0, D_003E7800, D_003E7810, D_003E7820, D_003E7830,
                             D_003E7840, D_003E7850);
                self->f4F4 = 1;
            }
        } else {
            f32 cur = getf(sub(self, 0x148), 0x58);
            if (getf(sub(self, 0x148), 0x48) * 0.5f < cur && !self->f4F4)
                self->f4F8 = 1;
        }
    }
    {
        msg_init(&m, self);
        FUN_00258758(self, &m);
    }
    if (!self->f4EC && self->f4F0 && self->mode == 4) {
        f32 cur = getf(sub(self, 0x148), 0x58);
        if (cur < getf(sub(self, 0x148), 0x48) * 0.5f) {
            self->f4EC = 1;
            self->aux->f64 = 0;
        }
    }
    if ((actor_get_flags(self) & 0x800000) && self->state != 0xF)
        FUN_002dd828(self);
    FUN_002dec40(self);
    if (self->state != 0xF) {
        Obj *o;
        {
            Obj *s = sub(self, 0x150);
            VEnt *e = VENT(s, 0x70);
            ((void (*)(void *, f32))e->fn)(THIS(s, e), 1.0f);
        }
        {
            VEnt *e = VENT(self, 0x8);
            pos = *((V3 *(*)(void *))e->fn)(THIS(self, e));
        }
        o = sub(self, 0x18);
        if (self->f4AC) {
            {
                VEnt *e = VENT(self, 0x10);
                ((void (*)(void *, V3 *))e->fn)(THIS(self, e), &pos);
            }
            {
                VEnt *e = VENT(self, 0x20);
                ((void (*)(void *, Obj *))e->fn)(THIS(self, e), o);
            }
        }
        if (self->mode == 1 || self->mode == 3) {
            if (getf(sub(self, 0x148), 0x58) < 1.1f)
                FUN_002dd440(self);
        }
        if (actor_get_flags(FUN_002ca6c8(self)) & 0x800000)
            FUN_002cc2f0(self);
        if (self->f4A8 && !self->f4AC)
            FUN_002dcc50(self);
        if (self->aux)
            FUN_002e1340(self->aux, self->mode);
        FUN_002de5c8(self);
    }
}
