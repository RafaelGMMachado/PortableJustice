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

extern void FUN_0017c7e8(void *p);
extern void FUN_0017c808(void *p);

void FUN_0033b670(Contour *self)
{
    Path *p, *pn;
    Edge *e, *en;
    Triangles *t, *tn;

    if (self->widths) {
        FUN_0017c808(self->widths);
        self->widths = 0;
    }
    if (self->fills) {
        FUN_0017c808(self->fills);
        self->fills = 0;
    }
    if (self->lines) {
        FUN_0017c808(self->lines);
        self->lines = 0;
    }
    if (self->paths) {
        pn = self->paths;
        while (pn) {
            p = pn;
            pn = pn->next;
            en = p->first;
            while (en) {
                e = en;
                en = en->next;
                FUN_0017c7e8(e);
            }
            FUN_0017c7e8(p);
        }
        self->paths = 0;
    }
    if (self->closed) {
        pn = self->closed;
        while (pn) {
            p = pn;
            pn = pn->next;
            en = p->first;
            while (en) {
                e = en;
                en = en->next;
                FUN_0017c7e8(e);
            }
            FUN_0017c7e8(p);
        }
        self->closed = 0;
    }
    if (self->triangles) {
        tn = self->triangles;
        while (tn) {
            t = tn;
            tn = tn->next;
            if (t->vertices) {
                FUN_0017c808(t->vertices);
                t->vertices = 0;
            }
            FUN_0017c7e8(t);
        }
    }
}
