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

typedef struct Action {
    /* 0x00 */ s32 type;
    /* 0x04 */ void *item;
    /* 0x08 */ s16 id;
    char pad0A[0x62];
    /* 0x6C */ struct Action *next;
} Action;

extern void *FUN_0017c778(s32 size);
extern Action *FUN_00330e78(void *mem);
extern void FUN_003352e0(void *movie, Action *a);
extern void *FUN_0032c5d0(Reader *self);
extern void FUN_00331098(Action *list, void *a);

void FUN_0032ca40(Reader *self)
{
    Action *a = FUN_00330e78(FUN_0017c778(0x70));

    a->type = 4;
    for (;;) {
        void *n = FUN_0032c5d0(self);

        if (n)
            FUN_00331098(a, n);
        else
            break;
    }
    FUN_003352e0(self->movie, a);
}
