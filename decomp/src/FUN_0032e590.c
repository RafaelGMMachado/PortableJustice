#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad0[8];
    void *f8;
    char padC[0x20];
    char *buf;
    s64 pos;
} Reader;

extern void FUN_0032aea8(Reader *);
extern u32 lib_strlen(const char *); /* strlen */

void FUN_0032e590(Reader *self) {
    FUN_0032aea8(self);
    self->pos += 2;
    self->pos += lib_strlen(self->buf + (s32)self->pos) + 1;
}
