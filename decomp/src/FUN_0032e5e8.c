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
extern void FUN_00335018(void *, char *);

void FUN_0032e5e8(Reader *self) {
    char *s;

    FUN_0032aea8(self);
    s = self->buf + (s32)self->pos;
    self->pos += lib_strlen(s) + 1;
    FUN_00335018(self->f8, s);
}
