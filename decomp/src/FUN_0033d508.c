/* Desenha os registros de um texto do Flash, com cor, fonte e recorte. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    f32 a, b, c, d, tx, ty;
} Matrix;

typedef struct Record {
    char pad00[0x10];
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 height;
    /* 0x18 */ s64 color;
    /* 0x20 */ f32 x;
    /* 0x24 */ f32 y;
    /* 0x28 */ struct Record *next;
} Record;

typedef struct {
    char pad00[0x18];
    /* 0x18 */ f32 x0, x1, y0, y1;
    /* 0x28 */ s32 clip;
    char pad2C[0x14];
    /* 0x40 */ Matrix m;
    /* 0x58 */ Record *records;
    /* 0x5C */ s32 color;
} Text;

extern void *D_003F7580;
extern void *D_003F7584;
extern void *D_003F7588;

extern s32 FUN_0019c1a0(s32 x);
extern s32 FUN_0019c1c8(s32 y);
extern s32 screen_scale_x(f32 x);
extern s32 FUN_0019c088(f32 y);
extern Matrix *FUN_00329640(Matrix *m);
extern void FUN_003296c0(Matrix *out, Matrix *a, Matrix *b);
extern void FUN_003297d0(Matrix *d, Matrix *s);
extern u64 FUN_003280d8(void *ctx, s64 *color, s32 flag);
extern char *FUN_0033d310(Record *r);
extern s32 lib_strlen(const char *s);
extern void text_batch_begin(void *font, s32 a, s32 color, s32 alpha);
extern void text_set_clip(s32 x0, s32 y0, s32 x1, s32 y1);
extern void text_draw_ascii(s32 x, s32 y, char *s, s32 n);
extern void text_batch_end(void);

#define NONE ((s64 *)((__SIZE_TYPE__)0 - 1))

void FUN_0033d508(Text *self, Matrix *parent, void *ctx)
{
    Matrix m, m1, m2, t;
    s32 w, h, x0, y0, x1, y1;
    Matrix *p1, *p2;
    s64 *color, *last;
    Matrix *pt;
    f32 y;
    Record *r;

    w = FUN_0019c1a0(640);
    x0 = 0;
    x1 = w;
    h = FUN_0019c1c8(480);
    y0 = 0;
    y1 = h;
    if (self->clip) {
        x0 = screen_scale_x(self->x0);
        y0 = FUN_0019c088(self->y0);
        x1 = screen_scale_x(self->x1);
        y1 = FUN_0019c088(self->y1);
        if (y0 < 0 || y0 > h || y1 < 0 || y1 > h || x0 < 0 || x0 > w || x1 < 0 || x1 > w)
            return;
    }
    y = 0.0f;
    last = NONE;
    color = 0;
    FUN_00329640(&m);
    p1 = &m1;
    FUN_00329640(p1);
    p2 = &m2;
    FUN_00329640(p2);
    pt = &t;
    FUN_003296c0(pt, parent, &self->m);
    FUN_003297d0(p1, pt);
    for (r = self->records; r; r = r->next) {
        f32 x = 0.0f;
        f32 size;
        s32 alpha, dy;
        char *s;

        if (r->flags & 0x80) {
            if (r->flags & 1)
                x = r->x;
            if (r->flags & 2)
                y = r->y + 1.0f;
            if (r->flags & 4)
                color = &r->color;
        }
        size = r->height;
        m2.tx = x;
        m2.a = size;
        m2.d = size;
        m2.ty = y + 16.0f;
        alpha = 128;
        if (last != color) {
            u64 c;
            s32 cr, cg, cb;

            last = color;
            c = FUN_003280d8(ctx, color, 1);
            cr = (c & 0xFF) >> 1;
            cg = ((c >> 8) & 0xFF) >> 1;
            cb = ((c >> 16) & 0xFF) >> 1;
            alpha = ((c >> 24) & 0xFF) >> 1;
            self->color = cr | (cg << 8) | (cb << 16) | (alpha << 24);
        }
        dy = 0;
        FUN_003296c0(pt, p1, p2);
        FUN_003297d0(&m, pt);
        if (size < 0.305f) {
            text_batch_begin(D_003F7588, 5, self->color, alpha);
        } else if (size < 0.365f) {
            text_batch_begin(D_003F7584, 5, self->color, alpha);
        } else {
            text_batch_begin(D_003F7580, 5, self->color, alpha);
            dy = FUN_0019c088(2.5f);
        }
        s = FUN_0033d310(r);
        if (self->clip)
            text_set_clip(x0, y0, x1, y1);
        {
            s32 n = lib_strlen(s);
            s32 px = screen_scale_x(m.tx);

            text_draw_ascii(px, FUN_0019c088(m.ty) + dy, s, n);
        }
        text_batch_end();
    }
}
