/* Hypothesis: constructor of a box-shaped object (derived from FUN_00188550): reads two named
   size parameters and stores the min/max corners around the position, then clears per-player slots.
   The "memory" clobber keeps min.s/max.s in place relative to the stores (see FUN_001a2f00). */
#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"

typedef struct V3 {
    f32 x, y, z;
} V3;

typedef struct Self {
    void *vt;              /* 0x00 */
    char pad4[0x38 - 4];
    V3 pos;                /* 0x38 */
    char pad44[0x58 - 0x44];
    f32 minx;              /* 0x58 */
    f32 miny;
    f32 maxx;              /* 0x60 */
    f32 maxy;
    void *f68;
    s32 f6C[2];
    s32 f74[2];
    u8 f7C;
    s32 f80;
    s32 f84;
} Self;

extern char D_003B77C0[];
extern char D_003F84F0[];
extern char D_003F84F8[];
extern char D_003F8500[];
extern struct { s32 n; } D_003F85F8;
extern void GameObject_construct_00188550(Self *, s32, BYREF(V3), s32);
extern s32 FUN_00188b10(Self *, char *, s32);
extern void FUN_00188fd0(Self *, s64);
extern void *FUN_001889d8(Self *, char *, s32);
extern void FUN_00181d58(Self *);

static inline f32 fmin_(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b) : "memory");
#else
    r = a < b ? a : b;
#endif
    return r;
}

static inline f32 fmax_(f32 a, f32 b)
{
    f32 r;

#ifdef __mips__
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b) : "memory");
#else
    r = a > b ? a : b;
#endif
    return r;
}

Self *Trigger_construct(Self *self, BYREF_PARAM(V3, pos), s32 k)
{ BYREF_LOCAL(V3, pos)
    f32 w;
    f32 h;
    V3 *p;
    s32 i;

    GameObject_construct_00188550(self, 0, BYREF_ARG(pos), k);
    self->minx = 0.0f;
    self->miny = 0.0f;
    self->maxx = 0.0f;
    self->maxy = 0.0f;
    self->f68 = 0;
    self->f7C = 0;
    self->f80 = 0;
    self->f84 = 0;
    self->vt = D_003B77C0;
    w = FUN_00188b10(self, D_003F84F0, 0);
    h = -(f32)FUN_00188b10(self, D_003F84F8, 0);
    FUN_00188fd0(self, 0x200200);
    self->f68 = FUN_001889d8(self, D_003F8500, 0);
    p = &self->pos;
    {
        f32 x = p->x;
        f32 x2 = x + w;

        self->minx = fmin_(x, x2);
        x2 = fmax_(x, x2);
        {
            f32 y = p->y;

            self->maxx = x2;
            self->miny = fmin_(y, y + h);
        }
    }
    self->maxy = fmax_(p->y, p->y + h);
    FUN_00181d58(self);
    for (i = 0; i < D_003F85F8.n; i++) {
        self->f6C[i] = 0;
        self->f74[i] = 0;
    }
    return self;
}
