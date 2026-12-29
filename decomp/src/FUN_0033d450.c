#include "../include/common.h"

typedef struct {
    /* 0x00 */ s64 code;
    char pad08[8];
    /* 0x10 */ s64 glyph;
} Glyph;

typedef struct TextRecord {
    /* 0x00 */ Glyph *glyphs;
    /* 0x08 */ s64 count;
    /* 0x10 */ s32 flags;
    /* 0x14 */ f32 x;
    char pad18[0x10];
    /* 0x28 */ struct TextRecord *next;
} TextRecord;

typedef struct {
    char pad00[0x58];
    /* 0x58 */ TextRecord *records;
} Text;

void FUN_0033d450(Text *self, TextRecord *r)
{
    s64 i;

    r->next = 0;
    if (!self->records) {
        self->records = r;
    } else {
        TextRecord *p = self->records;
        f32 x = 0.0f;

        while (p->next) {
            if (p->flags & 8)
                x = p->x;
            p = p->next;
        }
        p->next = r;
        if (p->flags & 8)
            x = p->x;
        if (!(r->flags & 8))
            r->x = x;
    }
    if (r->count) {
        for (i = 0; i < r->count; i++)
            r->glyphs[(s32)i].glyph = r->glyphs[(s32)i].code;
    }
}
