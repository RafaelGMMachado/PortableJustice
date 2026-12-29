/* FUN_00192ab8: custo estimado entre duas celulas da grade, conforme o modo do objeto: 2 = distancia reta
 * arredondada, 1 = octogonal (34 na diagonal, 24 no passo reto), outros = Manhattan * 24.
 * Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;

typedef struct Grid {
    char pad[0x30];
    s32 width;              /* 0x30 */
} Grid;

typedef struct Path {
    char pad[0x1E];
    u8 mode;                /* 0x1E */
} Path;

extern Grid *D_003F7368;
extern void FUN_001923e0(V3 *out, s32 cell);
extern f64 lib_fptodp(f32);
extern f64 lib_sqrt(f64);
extern f64 lib_dpadd(f64, f64);
extern s32 lib_dptoli(f64);

static inline s32 iabs(s32 v)
{
    return v < 0 ? -v : v;
}

/* std::min por referencia */
static inline s32 *imin(s32 *a, s32 *b)
{
    s32 c = *b < *a;

    /* sem codigo gerado: acerta as prioridades do local-alloc ($v0/$v1/$a0) como no original */
    asm("" : "=r"(c) : "0"(c), "r"(*b));
    return c ? b : a;
}

static inline void to_xy(s32 cell, s32 *x, s32 *y)
{
    s32 w = D_003F7368->width;

    *x = cell % w;
    *y = cell / w;
}

static inline s32 octile(s32 x, s32 y)
{
    s32 m;

    x = iabs(x);
    y = iabs(y);
    m = *imin(&x, &y);
    return m * 34 + (x + y - m * 2) * 24;
}

s32 FUN_00192ab8(Path *self, s32 unused, s32 from, s32 to)
{
    V3 a;
    V3 b;
    s32 ax, ay, bx, by;
    s32 r;                  /* retorno unico: muda os registradores dos dois ramos inteiros */

    if (self->mode == 2) {
        FUN_001923e0(&a, from);
        FUN_001923e0(&b, to);
        r = lib_dptoli(lib_dpadd(lib_sqrt(lib_fptodp(
            (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y))), 0.5));
    } else if (self->mode == 1) {
        to_xy(from, &ax, &ay);
        to_xy(to, &bx, &by);
        r = octile(ax - bx, ay - by);
    } else {
        to_xy(from, &ax, &ay);
        to_xy(to, &bx, &by);
        r = (iabs(ax - bx) + iabs(ay - by)) * 24;
    }
    return r;
}
