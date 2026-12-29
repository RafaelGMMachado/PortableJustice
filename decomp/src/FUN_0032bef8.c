#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { f32 x0, x1, y0, y1; } Rect;

typedef struct {
    char pad00[0x80];
    /* 0x80 */ Rect bounds;
} Shape;

typedef struct Reader {
    char pad00[0x10];
    /* 0x10 */ Shape *shape;
    char pad14[0x18];
    /* 0x2C */ u8 *data;
    /* 0x30 */ s64 pos;
    char pad38[0x38];
    /* 0x70 */ s64 end;
    char pad78[8];
    /* 0x80 */ s64 fillBits;
    /* 0x88 */ s64 lineBits;
} Reader;

extern void FUN_0032aea8(Reader *self);

static inline s32 rd16(Reader *o)
{
    u8 *p = o->data + (s32)o->pos;

    o->pos += 2;
    return p[0] | (p[1] << 8);
}

extern void *FUN_0017c778(s32 size);
extern Shape *FShape_construct(void *mem, s32 id);
extern void FUN_0032aa70(Reader *self, Rect *r);
extern void FUN_0032b9e8(Reader *self, s32 alpha);
extern u64 FUN_0032af18(Reader *self, s64 n);
extern s32 FUN_0032b4c0(Reader *self, s32 *x, s32 *y, s32 alpha);
extern void FUN_003282c8(Reader *self, void *item);
extern void debug_print(s32 level, const char *fmt, ...);
extern const char D_003ECE90[];

void FUN_0032bef8(Reader *self, s32 alpha)
{
    Rect r;
    s32 x, y;
    s32 id;
    Shape *s;

    FUN_0032aea8(self);
    id = rd16(self);
    s = FShape_construct(FUN_0017c778(0xA0), id);
    if (!s) {
        debug_print(0x40000, D_003ECE90);
        self->pos = self->end;
        return;
    }
    self->shape = s;
    FUN_0032aa70(self, &r);
    s->bounds = r;
    FUN_0032b9e8(self, alpha);
    FUN_0032aea8(self);
    self->fillBits = (u16)FUN_0032af18(self, 4);
    self->lineBits = (u16)FUN_0032af18(self, 4);
    x = 0;
    y = 0;
    while (!FUN_0032b4c0(self, &x, &y, alpha))
        ;
    FUN_003282c8(self, s);
}
