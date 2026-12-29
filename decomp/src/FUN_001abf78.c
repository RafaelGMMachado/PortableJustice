#include "../include/common.h"

typedef struct { u8 kind; u8 pair[5][2]; } Entry;
typedef struct { Entry entry[10]; u8 pad[10]; } Row;
typedef struct {
    u8 f0;
    u8 f1;
    u8 first;
    u8 second;
    s32 index;
    s32 row;
    s32 column;
} State;

extern State D_0069E3E0;
extern Row D_003A5CF4[];

void FUN_001abf78(void)
{
    Row *r = &D_003A5CF4[D_0069E3E0.row];
    Entry *e = &r->entry[D_0069E3E0.column];
    u8 *p = e->pair[D_0069E3E0.index];

    p[1] = D_0069E3E0.second;
    p[0] = D_0069E3E0.first;
}
