#include "../include/common.h"

typedef struct {
    /* 0x00 */ s64 code;
    char pad08[8];
    /* 0x10 */ s64 glyph;
} Glyph;

typedef struct {
    /* 0x00 */ Glyph *glyphs;
    /* 0x08 */ s64 count;
} TextRecord;

extern char D_006D5550[];

char *FUN_0033d310(TextRecord *self)
{
    s64 i;

    for (i = 0; i < self->count; i++)
        D_006D5550[(s32)i] = self->glyphs[(s32)i].glyph + 0x20;
    D_006D5550[(s32)i] = 0;
    return D_006D5550;
}
