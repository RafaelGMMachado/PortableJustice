/* Lê as listas de preenchimentos e de linhas de uma forma do SWF. Nomes são hipóteses. */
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

typedef struct {
    f32 a, b, c, d, tx, ty;
} Matrix;

/* Chamada virtual do g++ 2.95: this ajustado pelo delta da entrada. */
#define VCALL(T, obj, n, args...) \
    ({ Shape *o_ = (Shape *)(obj); VEnt *e_ = &o_->vtbl[n]; ((T)e_->fn)((char *)o_ + e_->delta , ## args); })

extern void FUN_0032aea8(Reader *self);

static inline s32 rd16(Reader *o)
{
    u8 *p = o->data + (s32)o->pos;

    o->pos += 2;
    return p[0] | (p[1] << 8);
}

static inline u8 rd8(Reader *o)
{
    return o->data[(s32)o->pos++];
}

typedef void (*FnVoid)(void *);
typedef void (*FnInt)(void *, s32);

extern Matrix *FUN_00329640(Matrix *m);
extern void FUN_0032ab40(Reader *self, Matrix *m);

typedef void (*FnColor)(void *, u64);
typedef void (*FnBitmap)(void *, void *, Matrix *);
typedef void (*FnLine)(void *, s32, s32, u64);

asm(".extern D_003FA124, 4");
extern s32 D_003FA124;

extern void *FUN_00328310(Reader *self, s32 id);

static inline u64 rdcolor(Reader *o, s32 alpha)
{
    u64 r = rd8(o);
    u64 g = rd8(o);
    u64 b = rd8(o);

    if (alpha)
        return ((u64)rd8(o) << 24) | ((u64)r << 16) | ((u64)g << 8) | b;
    return 0xFF000000 | ((u64)r << 16) | ((u64)g << 8) | b;
}

void FUN_0032b9e8(Reader *self, s32 alpha)
{
    u32 n, n2;
    u16 i;

    D_003FA124 = 0;
    FUN_0032aea8(self);
    n = rd8(self);
    if (n == 0xFF)
        n = rd16(self);
    VCALL(FnVoid, self->shape, 2);
    VCALL(FnInt, self->shape, 8, n);
    for (i = 1; i <= n; i++) {
        s32 type;
        Matrix m;

        FUN_0032aea8(self);
        type = rd8(self);
        if (type & 0x10) {
            u32 k;
            u16 j;

            FUN_00329640(&m);
            FUN_0032ab40(self, &m);
            FUN_0032aea8(self);
            k = rd8(self);
            if (alpha) {
                for (j = 0; j < k; j++)
                    self->pos += 5;
            } else {
                for (j = 0; j < k; j++)
                    self->pos += 4;
            }
        } else if (type & 0x40) {
            s32 id;

            FUN_0032aea8(self);
            id = rd16(self);
            FUN_00329640(&m);
            FUN_0032ab40(self, &m);
            if (id != 0xFFFF) {
                void *bitmap;

                m.a *= 0.05f;
                m.b *= 0.05f;
                m.c *= 0.05f;
                m.d *= 0.05f;
                bitmap = FUN_00328310(self, id);
                if (bitmap) {
                    VCALL(FnBitmap, self->shape, 15, bitmap, &m);
                    D_003FA124 = 1;
                }
            }
        } else {
            VCALL(FnColor, self->shape, 13, rdcolor(self, alpha));
        }
    }
    FUN_0032aea8(self);
    n2 = rd8(self);
    if (n2 == 0xFF)
        n2 = rd16(self);
    VCALL(FnInt, self->shape, 9, n2);
    for (i = 1; i <= n2; i++) {
        s32 width = rd16(self);
        u64 r, g;
        u64 b;
        u64 color;

        FUN_0032aea8(self);
        r = rd8(self);
        g = rd8(self);
        b = rd8(self);
        if (alpha) {
            FUN_0032aea8(self);
            color = ((u64)rd8(self) << 24) | ((u64)r << 16) | ((u64)g << 8) | b;
        } else {
            color = 0xFF000000 | ((u64)r << 16) | ((u64)g << 8) | b;
        }
        VCALL(FnLine, self->shape, 14, i, width, color);
    }
}
