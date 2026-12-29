#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Reader {
    char pad00[8];
    /* 0x08 */ void *movie;
    char pad0C[0x20];
    /* 0x2C */ u8 *data;
    /* 0x30 */ s64 pos;
    char pad38[0x28];
    /* 0x60 */ s64 start;
    /* 0x68 */ s64 body;
    /* 0x70 */ s64 end;
    /* 0x78 */ s64 length;
    char pad80[0x430];
    /* 0x4B0 */ s32 soundFormat;
    /* 0x4B4 */ s32 soundRate;
    /* 0x4B8 */ s32 soundSize;
    /* 0x4BC */ s32 soundType;
    /* 0x4C0 */ s32 soundCount;
    /* 0x4C4 */ u8 *tables;
    /* 0x4C8 */ s32 tablesSize;
} Reader;

extern void FUN_0032aea8(Reader *self);

static inline s32 rd16(Reader *o)
{
    u8 *p = o->data + (s32)o->pos;

    o->pos += 2;
    return p[0] | (p[1] << 8);
}
extern void *FUN_0017c778(s32 size);
extern void *FBitmap_construct(void *mem, u16 id);
extern void FUN_00326e90(void *font, u8 *data, s64 size);
extern void FUN_003282c8(Reader *self, void *item);
extern void debug_print(s32 level, const char *fmt, ...);
extern const char D_003ECEC0[];

static inline u8 rd8(Reader *o)
{
    return o->data[(s32)o->pos++];
}

void FUN_0032c098(Reader *self)
{
    s32 id, skip;
    s64 size;
    void *font;

    FUN_0032aea8(self);
    id = rd16(self);
    FUN_0032aea8(self);
    skip = rd8(self);
    self->pos += skip;
    size = self->end - self->pos;
    font = FBitmap_construct(FUN_0017c778(0x88), id);
    if (!font) {
        debug_print(0x40000, D_003ECEC0);
        self->pos = self->end;
        return;
    }
    FUN_00326e90(font, self->data + (s32)self->pos, size);
    self->pos = self->end;
    FUN_003282c8(self, font);
}
