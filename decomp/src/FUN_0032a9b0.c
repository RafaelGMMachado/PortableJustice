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

static inline u64 rd32(Reader *o)
{
    u8 *p = o->data + (s32)o->pos;

    o->pos += 4;
    return p[0] | ((u64)p[1] << 8) | ((u64)p[2] << 16) | ((u64)p[3] << 24);
}

s32 FUN_0032a9b0(Reader *self)
{
    s32 v;
    s64 len;

    self->body = self->start = self->pos;
    FUN_0032aea8(self);
    v = rd16(self);
    len = v & 0x3F;
    v = (u32)v >> 6;
    if (len == 0x3F) {
        len = rd32(self);
        self->body += 4;
    }
    self->length = len;
    self->end = self->pos + len;
    return v;
}
