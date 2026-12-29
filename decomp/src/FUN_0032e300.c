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
extern u64 FUN_0032af18(Reader *self, s64 n);

void FUN_0032e300(Reader *self)
{
    FUN_0032aea8(self);
    self->pos++;
    self->soundFormat = FUN_0032af18(self, 4);
    self->soundRate = FUN_0032af18(self, 2);
    self->soundSize = FUN_0032af18(self, 1);
    self->soundType = FUN_0032af18(self, 1);
    FUN_0032aea8(self);
    self->soundCount = rd16(self);
}
