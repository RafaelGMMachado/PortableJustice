/* Converte os contornos de uma forma do Flash em triângulos e libera os contornos. Nomes são hipóteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    s32 v[3];
} Index3;

typedef struct Point {
    /* 0x00 */ f32 x, y;
    char pad08[8];
    /* 0x10 */ u64 color;
    char pad18[8];
    /* 0x20 */ u8 closed;
    char pad21[0x23];
    /* 0x44 */ struct Point *next;
} Point;

typedef struct Path {
    /* 0x00 */ s32 hole;
    char pad04[8];
    /* 0x0C */ Point *points;
    /* 0x10 */ s32 count;
    char pad14[0x10];
    /* 0x24 */ s32 done;
    /* 0x28 */ struct Path *next;
} Path;

typedef struct {
    /* 0x00 */ f32 x, y;
    char pad08[8];
    /* 0x10 */ u64 color;
    char pad18[8];
} Vert; /* 0x20 */

typedef struct {
    Vert v[3];
} Tri; /* 0x60 */

typedef struct Mesh {
    /* 0x00 */ s32 count;
    /* 0x04 */ Tri *tris;
    /* 0x08 */ struct Mesh *next;
} Mesh; /* 0x0C */

typedef struct Style {
    /* 0x00 */ s32 type;
    char pad04[4];
    /* 0x08 */ u16 line;
    char pad0A[2];
    /* 0x0C */ void *f0C;
    /* 0x10 */ void *f10;
    /* 0x14 */ void *f14;
    char pad18[0x1C];
    /* 0x34 */ Path *lines;
    /* 0x38 */ Path *paths;
    /* 0x3C */ Mesh *mesh;
    /* 0x40 */ struct Style *next;
} Style;

typedef struct {
    char pad00[0x78];
    /* 0x78 */ Style *styles;
} Shape;

extern f64 D_006D3AD0[][2];
extern f64 D_006D42D0[][2];
extern Index3 D_006D4AD0[];
extern u64 D_006D50D0[];
extern char D_003EF180[];

extern void FUN_0033c108(Shape *self, Style *s, s32 flag);
extern void FUN_0033c468(Shape *self, Path *p, s32 flag);
extern s32 FUN_00330a08(f64 (*poly)[2], s32 n, Point *p);
extern s32 polygon_triangulate(s32 contours, s32 *counts, f64 (*v)[2], Index3 *out);
extern void *lib_memset(void *, s32, u32);
/* const: no original é a conversão f32 -> f64 embutida, que o compilador trata como função pura */
extern f64 lib_fptodp(f32 v) __attribute__((const));
extern f32 lib_dptofp(f64 v); /* double -> float */
extern void *FUN_0017c778(s32 size);
extern void *FUN_0017c7a0(s32 size);
extern void FUN_0017c7e8(void *p);
extern void FUN_0017c808(void *p);
extern void heap_shutdown_all(void);
extern void debug_print(s32, const char *, ...);

static inline Vert *vert_at(Tri *tris, s32 t, s32 i)
{
    return (Vert *)(t * sizeof(Tri) + (__SIZE_TYPE__)tris + i * sizeof(Vert));
}

static inline void set_vert(Mesh *m, s32 t, s32 i, s32 k)
{
    {
        Vert *v = vert_at(m->tris, t, i);
        v->x = lib_dptofp(D_006D42D0[k][0]);
    }
    {
        Vert *v = vert_at(m->tris, t, i);
        v->y = lib_dptofp(D_006D42D0[k][1]);
    }
    vert_at(m->tris, t, i)->color = D_006D50D0[k];
}

/* o resultado passa por um temporário, como na conversão embutida */
#define widen(v) ({ f64 r_ = FUN_00345a88(v); r_; })

static inline s32 is_open(Point *p)
{
    return (p->closed ^ 1) & 1;
}

static inline void free_paths(Path *p)
{
    while (p) {
        Path *cur = p;
        Point *v;

        p = p->next;
        v = cur->points;
        while (v) {
            Point *old = v;

            v = v->next;
            FUN_0017c7e8(old);
        }
        cur->points = 0;
        FUN_0017c7e8(cur);
    }
}

void FShape_v27(Shape *const self, s32 flag)
{
    Style *s;

    D_006D50D0[0] = 0x0FF00000;
    D_006D42D0[0][0] = 0.0;
    D_006D42D0[0][1] = 0.0;
    for (s = self->styles; s; s = s->next) {
        Path *p;

        if (s->type == 0x40 || s->type == 0x10 || s->type == 0x12)
            continue;
        FUN_0033c108(self, s, flag);
        for (p = s->paths; p; p = p->next) {
            p->done = 0;
            if (p->points && (flag || (s->line && !is_open(p->points))) && p->count >= 3)
                FUN_0033c468(self, p, flag);
        }
        for (p = s->paths; p; p = p->next) {
            s32 counts[16];
            s32 i, j, contours, holes, n, nc, nv, total;
            Point *v;
            Path *q;
            Mesh *m;

            if (p->done || p->hole)
                continue;
            lib_memset(counts, 0, sizeof(counts));
            holes = 0;
            nc = 0;
            nv = 1;
            i = 0;
            for (v = p->points; v; v = v->next) {
                {
                    f64 *a = &D_006D42D0[nv][0];
                    f64 *b = &D_006D3AD0[i][0];

                    *a = widen(v->x);
                    *b = *a;
                }
                {
                    f64 *a = &D_006D42D0[nv][1];
                    f64 *b = &D_006D3AD0[i++][1];

                    *a = *b = widen(v->y);
                }
                D_006D50D0[nv] = v->color;
                nv++;
                if (nv >= 128) {
                    debug_print(0x40000, D_003EF180, nv);
                    return;
                }
            }
            D_006D3AD0[i][0] = D_006D3AD0[0][0];
            D_006D3AD0[i][1] = D_006D3AD0[0][1];
            p->done = 1;
            contours = 1;
            counts[nc++] = p->count;
            total = p->count;
            for (q = s->paths; q; q = q->next) {
                if (q->done || !q->hole)
                    continue;
                if (FUN_00330a08(D_006D3AD0, p->count, q->points)) {
                    q->done = 1;
                    for (v = q->points; v; v = v->next) {
                        D_006D42D0[nv][0] = widen(v->x);
                        D_006D42D0[nv][1] = widen(v->y);
                        D_006D50D0[nv] = v->color;
                        nv++;
                        if (nv >= 128) {
                            debug_print(0x40000, D_003EF180, nv);
                            return;
                        }
                    }
                    contours++;
                    holes++;
                    counts[nc++] = q->count;
                    total += q->count;
                }
            }
            if (total < 3)
                continue;
            m = FUN_0017c778(sizeof(Mesh));
            if (!m)
                continue;
            if (total == 3) {
                m->count = 1;
                m->tris = FUN_0017c7a0(0x60);
                if (!m->tris)
                    continue;
                for (j = 0; j < 3; j++)
                    set_vert(m, 0, j, j + 1);
                if (!s->mesh)
                    m->next = 0;
                else
                    m->next = s->mesh;
                s->mesh = m;
            } else {
                polygon_triangulate(contours, counts, D_006D42D0, D_006D4AD0);
                {
                    s32 extra = holes * 2 - 2;

                    total += extra;
                }
                n = total;
                m->count = total;
                m->tris = FUN_0017c7a0(total * 0x60);
                if (m->tris) {
                    for (i = 0; i < n; i++) {
                        for (j = 0; j < 3; j++)
                            set_vert(m, i, j, D_006D4AD0[i].v[j]);
                    }
                    if (!s->mesh)
                        m->next = 0;
                    else
                        m->next = s->mesh;
                    s->mesh = m;
                } else {
                    FUN_0017c7e8(m);
                    return;
                }
            }
        }
        if (s->f0C) {
            FUN_0017c808(s->f0C);
            s->f0C = 0;
        }
        if (s->f10) {
            FUN_0017c808(s->f10);
            s->f10 = 0;
        }
        if (s->f14) {
            FUN_0017c808(s->f14);
            s->f14 = 0;
        }
        free_paths(s->lines);
        s->lines = 0;
        free_paths(s->paths);
        s->paths = 0;
    }
    heap_shutdown_all();
}
