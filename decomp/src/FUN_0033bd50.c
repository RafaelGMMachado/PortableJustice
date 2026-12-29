#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 delta; s16 index; void (*fn)(void *self, f32 x, f32 y); } VEnt;

typedef struct Edge {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ u16 width;
    /* 0x10 */ u64 color;
    /* 0x18 */ u64 lineColor;
    /* 0x20 */ u8 flags;
    /* 0x24 */ s32 fill0;
    /* 0x28 */ s32 fill1;
    /* 0x30 */ u64 color0;
    /* 0x38 */ u64 color1;
    /* 0x40 */ struct Edge *prev;
    /* 0x44 */ struct Edge *next;
} Edge;

typedef struct Path {
    /* 0x00 */ s32 solid;
    /* 0x04 */ s32 fill0;
    /* 0x08 */ s32 fill1;
    /* 0x0C */ Edge *first;
    /* 0x10 */ s32 count;
    char pad14[0x14];
    /* 0x28 */ struct Path *next;
} Path;

typedef struct Triangles {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ void *vertices;
    /* 0x08 */ struct Triangles *next;
} Triangles;

typedef struct Contour {
    char pad00[0xC];
    /* 0x0C */ u16 *widths;
    /* 0x10 */ u64 *fills;
    /* 0x14 */ u64 *lines;
    char pad18[0x1C];
    /* 0x34 */ Path *paths;
    /* 0x38 */ Path *closed;
    /* 0x3C */ Triangles *triangles;
    /* 0x40 */ struct Contour *next;
} Contour;

typedef struct {
    char pad00[0x2C];
    /* 0x2C */ VEnt *vtbl;
    /* 0x30 */ u8 flags;
    /* 0x34 */ s32 fill0;
    /* 0x38 */ s32 fill1;
    /* 0x40 */ u64 color0;
    /* 0x48 */ u64 color1;
    /* 0x50 */ s32 line;
    /* 0x54 */ u16 width;
    /* 0x58 */ u64 lineColor;
    /* 0x60 */ f32 x;
    /* 0x64 */ f32 y;
    char pad68[8];
    /* 0x70 */ Edge *edge;
    /* 0x74 */ Path *path;
    /* 0x78 */ Contour *head;
    /* 0x7C */ Contour *cur;
} Shape;

extern void *FUN_0017c778(s32 size);
extern f32 FUN_0019c1f0(f32 x);
extern f32 FUN_0019c268(f32 y);

void FShape_v3(Shape *self, f32 x, f32 y)
{
    Path *p = FUN_0017c778(sizeof(Path));

    if (p) {
        Edge *e = FUN_0017c778(sizeof(Edge));
        f32 fy;
        u64 color0, color1, col;
        u8 flags;
        s32 fill0, fill1;
        Contour *c;

        e->x = FUN_0019c1f0(x);
        fy = FUN_0019c268(y);
        col = (u64)0xFF00 << 16;
        color0 = self->color0;
        color1 = self->color1;
        flags = self->flags;
        c = self->cur;
        fill0 = self->fill0;
        fill1 = self->fill1;
        e->y = fy;
        e->width = 1;
        e->lineColor = col;
        /* asm vazio: color0, color1 e flags seguem vivos depois dos stores, que saem na ordem do fonte */
        asm("" : "=r"(e) : "0"(e), "r"(color0), "r"(color1), "r"(flags));
        e->color0 = color0;
        e->color1 = color1;
        e->flags = flags;
        p->count = 1;
        self->x = x;
        self->y = y;
        self->edge = e;
        p->fill0 = fill0;
        p->fill1 = fill1;
        /* ramos iguais: só dividem o bloco básico (o desvio some depois da alocação) */
        if (fill1)
            e->color = col;
        else
            e->color = col;
        e->fill0 = fill0;
        e->fill1 = fill1;
        e->prev = 0;
        e->next = 0;
        p->first = e;
        p->solid = 0;
        p->next = 0;
        if (c->paths)
            p->next = c->paths;
        c->paths = p;
        self->path = p;
    }
}
