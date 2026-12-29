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

typedef struct Record {
    char pad00[0x28];
    /* 0x28 */ void *color;
    /* 0x2C */ struct Record *next;
} Record;

typedef struct {
    char pad00[0x38];
    /* 0x38 */ Record *records;
} Button;

extern void *FUN_0017c778(s32 size);
extern void *FUN_00327c50(void *mem);
extern Button *FUN_00328310(Reader *self, u16 id);
extern void FUN_0032acc8(Reader *self, void *color, s32 alpha);

void FUN_0032e4f0(Reader *self)
{
    Record *r;

    FUN_0032aea8(self);
    for (r = FUN_00328310(self, rd16(self))->records; r; r = r->next) {
        r->color = FUN_00327c50(FUN_0017c778(0x24));
        FUN_0032acc8(self, r->color, 0);
    }
}
