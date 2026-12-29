/* Tag 37 do SWF (DefineEditText): cria o campo de texto. Nomes são hipóteses. */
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

asm(".extern D_003FA118, 4");
asm(".extern D_003FA11C, 4");
extern s32 D_003FA118;
extern s32 D_003FA11C;

typedef struct { f32 x0, x1, y0, y1; } Rect;

typedef struct {
    char pad00[8];
    /* 0x08 */ s64 depth;
    char pad10[0x48];
    /* 0x58 */ s32 flags;
    char pad5C[2];
    /* 0x5E */ u16 maxLength;
    char pad60[0x20];
    /* 0x80 */ u64 color;
    /* 0x88 */ u64 color0;
} EditText;

asm(".extern D_003FA120, 4");
asm(".extern D_003FA130, 8");
asm(".extern D_003FA138, 8");
extern s32 D_003FA120;
extern s64 D_003FA130;
extern s64 D_003FA138;
extern char D_003FA148[];

extern void *FUN_0017c778(s32 size);
extern EditText *FTextField_construct(void *mem, s32 id);
extern void FUN_003282c8(Reader *self, void *obj);
extern void FUN_0032aa70(Reader *self, Rect *r);
extern void FUN_0033dcd0(EditText *t, Rect *r);
extern void FUN_0033ddf8(EditText *t, s32 height);
extern void FUN_0033dd48(EditText *t, s32 align, s32 left, s32 right, s32 indent, s32 leading);
extern void FUN_0033dd60(EditText *t, char *name);
extern void FUN_0033dea0(EditText *t, char *text);
extern void flash_set_variable(void *vars, char *name, char *value, s32 flag);
extern u32 lib_strlen(const char *s);

static inline char *rdstr(Reader *o)
{
    char *s = (char *)o->data + (s32)o->pos;

    o->pos += lib_strlen(s) + 1;
    return s;
}

void FUN_0032d000(Reader *self)
{
    Rect r;
    EditText *t;
    s32 id, flags;
    char *name;

    FUN_0032aea8(self);
    id = rd16(self);
    t = FTextField_construct(FUN_0017c778(0xA8), id);
    FUN_003282c8(self, t);
    t->depth = D_003FA120 ? D_003FA138 : D_003FA130;
    self->shape = (Shape *)t;
    asm(""); /* barreira do escalonador: mantém as leituras acima antes da chamada, como no jogo */
    FUN_0032aa70(self, &r);
    FUN_0033dcd0(t, &r);
    FUN_0032aea8(self);
    flags = rd16(self);
    t->flags = flags;
    if (flags & 1) {
        FUN_0032aea8(self);
        self->pos += 2;
        FUN_0032aea8(self);
        FUN_0033ddf8(t, rd16(self));
    }
    if (flags & 4) {
        u64 cr, cg, cb, c;

        FUN_0032aea8(self);
        cr = rd8(self);
        cg = rd8(self);
        cb = rd8(self);
        FUN_0032aea8(self);
        c = ((u64)rd8(self) << 24) | (cr << 16) | (cg << 8) | cb;
        t->color0 = c;
        t->color = c;
    }
    if (flags & 2) {
        FUN_0032aea8(self);
        t->maxLength = rd16(self);
    }
    if (flags & 0x2000) {
        s32 align, left, right, indent;

        FUN_0032aea8(self);
        align = rd8(self);
        FUN_0032aea8(self);
        left = rd16(self);
        FUN_0032aea8(self);
        right = rd16(self);
        FUN_0032aea8(self);
        indent = rd16(self);
        FUN_0032aea8(self);
        FUN_0033dd48(t, align, left, right, indent, rd16(self));
    }
    FUN_0032aea8(self);
    name = rdstr(self);
    if (name) {
        FUN_0033dd60(t, name);
        flash_set_variable(self->movie, name, D_003FA148, 0);
    }
    if (flags & 0x80) {
        char *text;

        FUN_0032aea8(self);
        text = rdstr(self);
        FUN_0033dea0(t, text);
        if (name)
            flash_set_variable(self->movie, name, text, 0);
    }
}
