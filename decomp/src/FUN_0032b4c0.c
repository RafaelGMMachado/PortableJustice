/* Lê um registro de forma do SWF (SHAPERECORD): troca de estilo, reta ou curva. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct {
    s16 delta;
    s16 index;
    void (*fn)();
} VEnt;

typedef struct Shape {
    char pad00[0x2C];
    /* 0x2C */ VEnt *vtbl;
} Shape;

typedef struct Reader {
    char pad00[8];
    /* 0x08 */ void *movie;
    char pad0C[4];
    /* 0x10 */ Shape *shape;
    char pad14[0x18];
    /* 0x2C */ u8 *data;
    /* 0x30 */ s64 pos;
    char pad38[0x48];
    /* 0x80 */ s64 fillBits;
    /* 0x88 */ s64 lineBits;
} Reader;

/* Chamada virtual do g++ 2.95: this ajustado pelo delta da entrada. */
#define VCALL(T, obj, n, args...) \
    ({ Shape *o_ = (Shape *)(obj); VEnt *e_ = &o_->vtbl[n]; ((T)e_->fn)((char *)o_ + e_->delta , ## args); })

extern u64 FUN_0032af18(Reader *self, s64 n);
extern s64 FUN_0032aeb8(Reader *self, s64 n);

static inline u16 rdbits(Reader *o, s64 n)
{
    return FUN_0032af18(o, n);
}

typedef void (*FnInt)(void *, s32);
typedef void (*FnPoint)(void *, f32, f32);

asm(".extern D_003FA118, 4");
asm(".extern D_003FA11C, 4");
asm(".extern D_003FA124, 4");
asm(".extern D_003FA128, 4");
extern s32 D_003FA118;
extern s32 D_003FA11C;
extern s32 D_003FA124;
extern struct { s32 v; } D_003FA128;

extern void FUN_0032b9e8(Reader *self, s32 alpha);

s32 FUN_0032b4c0(Reader *self, s32 *x, s32 *y, s32 alpha)
{
    s32 edge = FUN_0032af18(self, 1) != 0;

    if (!edge) {
        u16 flags = rdbits(self, 5);

        if (flags == 0) {
            D_003FA124 = 0;
            return 1;
        }
        if (flags & 1) {
            u16 n = rdbits(self, 5);
            s64 dx = FUN_0032aeb8(self, n);
            s64 dy = FUN_0032aeb8(self, n);

            *x = dx;
            *y = dy;
            if (dx == 0 && dy == 0) {
                D_003FA128.v = 1;
            } else {
                D_003FA128.v = 0;
                VCALL(FnPoint, self->shape, 3, *x * 0.05f, *y * 0.05f);
            }
        }
        if (flags & 2) {
            s32 style = FUN_0032af18(self, self->fillBits);

            if (!D_003FA118 && !D_003FA11C && !D_003FA128.v)
                VCALL(FnInt, self->shape, 10, style);
            else if (D_003FA118)
                VCALL(FnInt, self->shape, 16, style);
        }
        if (flags & 4) {
            s32 style = FUN_0032af18(self, self->fillBits);

            if (!D_003FA124 && !D_003FA118 && !D_003FA11C && !D_003FA128.v)
                VCALL(FnInt, self->shape, 11, style);
            else if (D_003FA118)
                VCALL(FnInt, self->shape, 16, style);
        }
        if (flags & 8) {
            s32 style = FUN_0032af18(self, self->lineBits);

            if (!D_003FA118 && !D_003FA11C && !D_003FA128.v)
                VCALL(FnInt, self->shape, 12, style);
        }
        if (flags & 0x10) {
            D_003FA128.v = 0;
            FUN_0032b9e8(self, alpha);
            self->fillBits = rdbits(self, 4);
            self->lineBits = rdbits(self, 4);
        }
        return (flags >> 7) & 1;
    }
    if (FUN_0032af18(self, 1)) {
        u16 n = rdbits(self, 4) + 2;

        if (FUN_0032af18(self, 1)) {
            s64 dx = FUN_0032aeb8(self, n);
            s64 dy = FUN_0032aeb8(self, n);

            *x += (s32)dx;
            *y += (s32)dy;
        } else if (FUN_0032af18(self, 1)) {
            *y += (s32)FUN_0032aeb8(self, n);
        } else {
            *x += (s32)FUN_0032aeb8(self, n);
        }
        VCALL(FnPoint, self->shape, 4, *x * 0.05f, *y * 0.05f);
    } else {
        u16 n = rdbits(self, 4) + 2;
        s64 dx = FUN_0032aeb8(self, n);
        s64 dy = FUN_0032aeb8(self, n);

        *x += (s32)dx;
        *y += (s32)dy;
        VCALL(FnPoint, self->shape, 5, *x * 0.05f, *y * 0.05f);
        {
            s64 ax = FUN_0032aeb8(self, n);
            s64 ay = FUN_0032aeb8(self, n);

            *x += (s32)ax;
            *y += (s32)ay;
        }
        VCALL(FnPoint, self->shape, 6, *x * 0.05f, *y * 0.05f);
    }
    return 0;
}
