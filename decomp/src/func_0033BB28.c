#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Contour {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 translucent;
    /* 0x08 */ u16 fillCount;
    /* 0x0A */ u16 lineCount;
    /* 0x0C */ u16 *widths;
    /* 0x10 */ u64 *fills;
    /* 0x14 */ u64 *lines;
    char pad18[0x28];
    /* 0x40 */ struct Contour *next;
} Contour;

typedef struct Edge {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ u16 width;
    /* 0x0A */ char pad0A[0xE];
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
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 fill0;
    /* 0x08 */ s32 fill1;
    /* 0x0C */ Edge *first;
    /* 0x10 */ s32 count;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ struct Path *next;
} Path;

typedef struct {
    char pad00[0x30];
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
extern void *FUN_0017c7a0(s32 size);
extern void FUN_0017c808(void *p);

void FShape_v12(Shape *self, s32 line)
{
    if (self->cur && self->cur->lines) {
        if (line == 0) {
            self->flags &= ~2;
            self->width = 1;
            self->lineColor = 0;
        } else {
            self->width = self->cur->widths[line - 1];
            self->lineColor = self->cur->lines[line - 1];
            self->flags |= 2;
        }
        if (self->path && self->path->count == 1) {
            self->edge->flags = self->flags;
            self->edge->lineColor = self->lineColor;
            self->edge->width = self->width;
        }
        if ((self->lineColor >> 24) < 0xFF)
            self->cur->translucent = 1;
    }
}
