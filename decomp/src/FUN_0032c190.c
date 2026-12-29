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
extern void *FUN_0017c7a0(s32 size);
extern void FUN_0017c808(void *p);
extern void lib_memcpy(void *dst, const void *src, s32 n);

static inline void *newarr(s64 n)
{
    return FUN_0017c7a0(n);
}

void FUN_0032c190(Reader *self)
{
    u8 *p;
    s32 n;

    if (self->tables)
        FUN_0017c808(self->tables);
    p = newarr(self->length);
    self->tables = p;
    self->tablesSize = self->length;
    n = self->tablesSize;
    if (p) {
        FUN_0032aea8(self);
        lib_memcpy(p, self->data + (s32)self->pos, n);
        self->pos += n;
    }
}
