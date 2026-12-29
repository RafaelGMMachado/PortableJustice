/* Tag 46 do SWF (DefineMorphShape): lê a forma inicial e a final. Nomes são hipóteses. */
#include "../include/common.h"

typedef struct {
    s16 delta;
    s16 index;
    void (*fn)();
} VEnt;

typedef struct { char pad00[0xA0]; } Path;

typedef struct Shape {
    char pad00[0x2C];
    /* 0x2C */ VEnt *vtbl;
    char pad30[0x58];
    /* 0x088 */ Path start;
    /* 0x128 */ Path end;
    /* 0x1C8 */ Path *cur;
    char pad1CC[0xC];
} Shape; /* 0x1D8 */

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

static inline u16 rdbits(Reader *o, s64 n)
{
    return FUN_0032af18(o, n);
}

asm(".extern D_003FA118, 4");
asm(".extern D_003FA11C, 4");
typedef struct { s32 v; } Flag;

extern s32 D_003FA118; /* lendo a forma inicial */
extern s32 D_003FA11C; /* lendo a forma final */

typedef void (*FnVoid)(void *);
typedef void (*FnInt)(void *, s32);

extern Matrix *FUN_00329640(Matrix *m);
extern void FUN_0032ab40(Reader *self, Matrix *m);

typedef struct { f32 x0, x1, y0, y1; } Rect;

extern void *FUN_0017c778(s32 size);
extern Shape *FUN_003299c8(void *mem, u32 id);
extern void FUN_003282c8(Reader *self, Shape *s);
extern void FUN_0032aa70(Reader *self, Rect *r);
extern void FUN_00329ae8(Shape *s, u64 c0, u64 c1);
extern void FUN_00329af8(Shape *s, u64 c0, u64 c1);
extern s32 FUN_0032b4c0(Reader *self, s32 *x, s32 *y, s32 alpha);

static inline u64 rd32(Reader *o)
{
    u8 *p = o->data + (s32)o->pos;

    o->pos += 4;
    return p[0] | ((u64)p[1] << 8) | ((u64)p[2] << 16) | ((u64)p[3] << 24);
}

static inline u64 rdrgba(Reader *o)
{
    u64 r = rd8(o);
    u64 g = rd8(o);
    u64 b = rd8(o);
    u64 a = rd8(o);

    return b | ((a << 24) | (r << 16) | (g << 8));
}

void FUN_0032d410(Reader *self)
{
    Rect r0, r1;
    Shape *s;
    s64 end;
    s32 id, n, i;
    s32 x, y;

    FUN_0032aea8(self);
    id = rd16(self);
    s = FUN_003299c8(FUN_0017c778(0x1D8), id);
    FUN_003282c8(self, s);
    self->shape = s;
    FUN_0032aa70(self, &r0);
    FUN_0032aa70(self, &r1);
    FUN_0032aea8(self);
    {
        s64 offset = rd32(self);

        end = self->pos + offset;
    }

    FUN_0032aea8(self);
    n = rd8(self);
    if (n >= 0xFF)
        n = rd16(self);
    VCALL(FnInt, s, 8, n);
    if (n != 0) {
      i = n;
      do {
        s32 type;
        Matrix m0;

        FUN_0032aea8(self);
        type = rd8(self);
        if (type & 0x10) {
            Matrix m1;
            s32 cnt, k;

            FUN_00329640(&m0);
            FUN_00329640(&m1);
            FUN_0032ab40(self, &m0);
            FUN_0032ab40(self, &m1);
            FUN_0032aea8(self);
            cnt = rd8(self);
            if (cnt != 0) {
                k = cnt;
                do {
                    self->pos += 10;
                } while (--k != 0);
            }
        } else if (type & 0x40) {
            Matrix m1;

            FUN_0032aea8(self);
            self->pos += 2;
            FUN_00329640(&m0);
            FUN_00329640(&m1);
            FUN_0032ab40(self, &m0);
            FUN_0032ab40(self, &m1);
        } else {
            u64 c0 = rdrgba(self);
            u64 c1 = rdrgba(self);

            FUN_00329ae8(s, c0, c1);
        }
      } while (--i != 0);
    }

    FUN_0032aea8(self);
    n = rd8(self);
    if (n >= 0xFF)
        n = rd16(self);
    VCALL(FnInt, s, 9, n);
    if (n != 0) {
      i = n;
      do {
        u64 c0, c1;

        self->pos += 4;
        c0 = rdrgba(self);
        c1 = rdrgba(self);
        FUN_00329af8(s, c0, c1);
      } while (--i != 0);
    }

    FUN_0032aea8(self);
    self->fillBits = rdbits(self, 4);
    self->lineBits = rdbits(self, 4);
    /* o 1 gravado como membro de struct e o 0 como escalar: é o que dá a ordem de stores do original */
    x = 0;
    ((Flag *)&D_003FA118)->v = 1;
    y = 0;
    D_003FA11C = 0;
    s->cur = &s->start;
    VCALL(FnVoid, s, 2);
    do {
    } while (!FUN_0032b4c0(self, &x, &y, 1));
    if (self->pos == end) {
        FUN_0032aea8(self);
        self->fillBits = rdbits(self, 4);
        self->lineBits = rdbits(self, 4);
        x = 0;
        ((Flag *)&D_003FA11C)->v = 1;
        y = 0;
        D_003FA118 = 0;
        s->cur = &s->end;
        VCALL(FnVoid, s, 2);
        do {
        } while (!FUN_0032b4c0(self, &x, &y, 1));
        D_003FA11C = 0;
    }
}
