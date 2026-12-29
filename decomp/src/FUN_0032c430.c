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

static inline u8 rd8(Reader *o)
{
    return o->data[(s32)o->pos++];
}

extern void *FUN_0017c778(s32 size);
extern void *FButton_construct(void *mem, u16 id, s64 track);
extern void *FUN_0032c228(Reader *self, s32 ext);
extern void FUN_003275b8(void *b, void *rec);
extern void *FUN_0032c5d0(Reader *self);
extern void FUN_00327660(void *b, void *act);
extern void FUN_00327600(void *b, s32 cond);
extern void FUN_003282c8(Reader *self, void *item);

void FUN_0032c430(Reader *self)
{
    s32 id, off, cond;
    void *b;

    FUN_0032aea8(self);
    id = rd16(self);
    b = FButton_construct(FUN_0017c778(0x70), id, 1);
    if (b) {
        FUN_0032aea8(self);
        self->pos++;
        FUN_0032aea8(self);
        off = rd16(self);
        for (;;) {
            void *r = FUN_0032c228(self, 1);

            if (r)
                FUN_003275b8(b, r);
            else
                break;
        }
        while (off) {
            FUN_0032aea8(self);
            off = rd16(self);
            FUN_0032aea8(self);
            cond = rd16(self);
            for (;;) {
                void *a = FUN_0032c5d0(self);

                if (a)
                    FUN_00327660(b, a);
                else
                    break;
            }
            FUN_00327600(b, cond);
        }
        FUN_003282c8(self, b);
    }
}
