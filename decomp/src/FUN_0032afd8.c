#include "../include/common.h"

typedef struct {
    char pad0[8];
    void *f8;
    char padC[0x20];
    char *buf;
    s64 pos;
} Reader;

extern void FUN_0032aea8(Reader *);

void FUN_0032afd8(Reader *self) {
    FUN_0032aea8(self);
    self->pos += 2;
}
