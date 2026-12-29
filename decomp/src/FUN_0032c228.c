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

static inline u8 rd8(Reader *o)
{
    return o->data[(s32)o->pos++];
}

typedef struct { f32 m[6]; } Matrix;

typedef struct {
    /* 0x00 */ s32 states;
    /* 0x04 */ void *item;
    /* 0x08 */ s64 depth;
    /* 0x10 */ Matrix matrix;
    /* 0x28 */ void *color;
    /* 0x2C */ void *next;
} Record;

extern void *FUN_0017c778(s32 size);
extern Record *FUN_0039fde0(void *mem);
extern void *FUN_00328310(Reader *self, u16 id);
extern void FUN_0032ab40(Reader *self, Matrix *m);
extern void *FUN_00327c50(void *mem);
extern void FUN_0032acc8(Reader *self, void *color, s32 alpha);

Record *FUN_0032c228(Reader *self, s32 ext)
{
    s32 states;
    Record *r;

    FUN_0032aea8(self);
    states = rd8(self);
    if (!states)
        return 0;
    r = FUN_0039fde0(FUN_0017c778(sizeof(Record)));
    if (!r)
        return 0;
    r->states = states;
    FUN_0032aea8(self);
    r->item = FUN_00328310(self, rd16(self));
    FUN_0032aea8(self);
    r->depth = rd16(self);
    r->color = 0;
    FUN_0032ab40(self, &r->matrix);
    if (ext) {
        r->color = FUN_00327c50(FUN_0017c778(0x24));
        FUN_0032acc8(self, r->color, 1);
    }
    return r;
}
