/* Lê um registro de texto do SWF: mudança de estilo e glifos. Nomes são hipóteses. */
#include "../include/function_names.h"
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

extern void FUN_0032aea8(Reader *self);
extern u64 FUN_0032af18(Reader *self, s64 n);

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

typedef struct {
    /* 0x00 */ s64 index;
    /* 0x08 */ f32 advance;
    char pad0C[0xC];
} Glyph; /* 0x18 */

typedef struct {
    /* 0x00 */ Glyph *glyphs;
    /* 0x08 */ s64 count;
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 height;
    /* 0x18 */ u64 color;
    /* 0x20 */ f32 x;
    /* 0x24 */ f32 y;
    char pad28[8];
} TextRecord; /* 0x30 */

extern void *FUN_0017c778(s32 size);
extern void *FUN_0017c7a0(s32 size);
extern TextRecord *FUN_0033d288(void *mem);
extern f32 lib_floatdisf(s64 v);

/* u64 -> float do gcc (__floatdisf = FUN_00344a48). */
static inline f32 u64_to_float(u64 v)
{
    if ((s64)v >= 0) {
        return lib_floatdisf(v);
    } else {
        s64 low = v & 1;
        f32 f = lib_floatdisf(low | (v >> 1));

        return f + f;
    }
}

TextRecord *FUN_0032cab0(Reader *self, s32 glyphBits, s32 advanceBits, s32 alpha)
{
    TextRecord *t;
    s32 flags;
    s32 i;

    FUN_0032aea8(self);
    flags = rd8(self);
    if (flags == 0)
        return 0;
    t = FUN_0033d288(FUN_0017c778(0x30));
    t->flags = flags;
    if (flags & 0x80) {
        if (flags & 8) {
            FUN_0032aea8(self);
            self->pos += 2;
        }
        if (flags & 4) {
            s32 r, g;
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
            t->color = color;
        }
        if (flags & 1) {
            FUN_0032aea8(self);
            t->x = rd16(self) * 0.05f;
        }
        if (flags & 2) {
            FUN_0032aea8(self);
            t->y = rd16(self) * 0.05f;
        }
        if (flags & 8) {
            FUN_0032aea8(self);
            t->height = rd16(self) * 0.001f;
        }
        FUN_0032aea8(self);
        t->count = rd8(self);
    } else {
        t->count = flags;
        t->flags = 0;
    }
    { s64 n = t->count; t->glyphs = FUN_0017c7a0((s32)n * sizeof(Glyph)); }
    FUN_0032aea8(self);
    for (i = 0; i < t->count; i++) {
        t->glyphs[i].index = FUN_0032af18(self, glyphBits);
        {
            u64 v = FUN_0032af18(self, advanceBits);
            Glyph *g = (Glyph *)(i * sizeof(Glyph) + (__SIZE_TYPE__)t->glyphs);

            g->advance = u64_to_float(v) * 0.05f;
        }
    }
    return t;
}
