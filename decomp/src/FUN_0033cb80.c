/* FUN_0033cb80: desenha um elemento: tipo 0x40 = objeto unico transformado; senao percorre a lista de partes com uma cor. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    f32 v[8];
} Xform; /* 0x20 */

typedef struct {
    s32 f0;
    char pad4[12];
} Draw; /* 0x10 */

typedef struct Part {
    s32 f0;
    char *data; /* 0x04 */
    struct Part *next;
} Part;

typedef struct {
    s32 type;       /* 0x00 */
    char pad4[0x14];
    char *model;    /* 0x18 */
    Xform xform;    /* 0x1C */
    Part *parts;    /* 0x3C */
} Elem;

typedef struct {
    char pad0[0x18];
    char f18[0x10];
    s32 f28;
} Self;

extern s32 D_003FAA68;
extern void flash_set_scissor(Draw *d, s32 a, void *b);
#ifdef __mips__
extern void FUN_003296c0(Xform *out, Xform *a, Xform *b);
#else
/* no PC vale o retorno por valor da definição */
typedef struct { float m[6]; } Matrix23;
extern Matrix23 FUN_003296c0(const void *, const void *);
#define FUN_003296c0(out, a, b) (*(Matrix23 *)(out) = FUN_003296c0(a, b))
#endif
extern void FUN_00329810(Xform *x);
extern void FUN_00326fb8(char *model, Draw *d, void *ctx);
extern s64 FUN_003280d8(void *ctx, char *data, s32 flag);
extern void FUN_00330aa0(Draw *d, char *data, s32 a, s64 color);
extern void FUN_0033fbc0(Draw *d, char *a, s32 b);

void FUN_0033cb80(Self *self, Elem *elem, Xform *xf, void *ctx)
{
    Draw draw;
    Xform tmp;

    draw.f0 = D_003FAA68;
    flash_set_scissor(&draw, self->f28, self->f18);
    if (elem->type == 0x40) {
        FUN_003296c0(&tmp, xf, &elem->xform);
        FUN_00329810(&tmp);
        FUN_00326fb8(elem->model, &draw, ctx);
    } else if (elem->parts != 0) {
        s64 color = 0x80808080;
        Part *p;

        FUN_00329810(xf);
        if (ctx != 0) {
            color = FUN_003280d8(ctx, elem->parts->data + 0x10, 0);
        }
        for (p = elem->parts; p != 0; p = p->next) {
            FUN_00330aa0(&draw, p->data, p->f0, color);
        }
    }
    if (elem->type == 0x40) {
        FUN_0033fbc0(&draw, elem->model + 0x38, self->f28);
    } else {
        FUN_0033fbc0(&draw, 0, self->f28);
    }
}
