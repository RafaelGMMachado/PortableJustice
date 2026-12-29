#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Path {
    char pad00[0x10];
    /* 0x10 */ s32 count;
    char pad14[0x14];
    /* 0x28 */ struct Path *next;
} Path;

typedef struct Contour {
    char pad00[0x34];
    /* 0x34 */ Path *paths;
    char pad38[8];
    /* 0x40 */ struct Contour *next;
} Contour;

typedef struct Ratio {
    /* 0x00 */ f32 value;
    /* 0x04 */ struct Ratio *next;
} Ratio;

typedef struct {
    char pad00[0x30];
    /* 0x30 */ s32 vertexCount;
    char pad34[8];
    /* 0x3C */ f32 *ratios;
    char pad40[4];
    /* 0x44 */ f32 step;
    char pad48[4];
    /* 0x4C */ s32 ratioCount;
    char pad50[0xB0];
    /* 0x100 */ Contour *contours;
    char pad104[0xC8];
    /* 0x1CC */ Ratio *ratioList;
    /* 0x1D0 */ void *vertices;
} Morph;

extern void *FUN_0017c7a0(s32 size);
extern s32 D_003FA208;

void FMorph_v28(Morph *self)
{
    Contour *c;
    Path *p;
    Ratio *r;
    s32 i;

    self->vertexCount = 0;
    for (c = self->contours; c; c = c->next)
        for (p = c->paths; p; p = p->next)
            self->vertexCount += p->count;
    self->vertices = FUN_0017c7a0((self->vertexCount - 2) * 0x60);
    if (self->ratioCount > 0) {
        self->ratios = FUN_0017c7a0((self->ratioCount + 1) * sizeof(f32));
        if (self->ratios) {
            for (r = self->ratioList, i = 0; r; r = r->next, i++)
                self->ratios[i] = r->value;
            self->ratios[self->ratioCount] = 1.0f;
        }
        self->step = 1.0f / (f32)(self->ratioCount * D_003FA208);
    }
}
