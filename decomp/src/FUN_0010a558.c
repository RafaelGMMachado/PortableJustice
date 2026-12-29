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

void FUN_0010a558(Self *self, const char *name, s32 value, s32 slot) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        if (lib_strcasecmp(self->e[i].name, name) == 0) {
            break;
        }
    }
    self->e[i].v[slot] = value;
}
