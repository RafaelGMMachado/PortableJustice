#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    /* 0x00 */ s8 v[4];
    /* 0x04 */ char name[0x24];
} Entry;

typedef struct {
    /* 0x000 */ char pad0[0x1A2];
    /* 0x1A2 */ Entry e[74];
    /* 0xD32 */ char padD32[0x16];
    /* 0xD48 */ s8 count;
} Self;

extern s32 lib_strcasecmp(const char *, const char *);

void FUN_0010a4c8(Self *self, const char *name, s32 a, s32 b, s32 c) {
    s32 i;
    s8 flags;

    flags = a != 0;
    if (b != 0) {
        flags |= 2;
    }
    if (c != 0) {
        flags |= 4;
    }
    for (i = 0; i < self->count; i++) {
        if (lib_strcasecmp(self->e[i].name, name) == 0) {
            break;
        }
    }
    self->e[i].v[3] = flags;
}
