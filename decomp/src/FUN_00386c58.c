#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32;

typedef struct VEnt {
    s16 delta;
    s16 index;
    void (*fn)(void *self, s32 flags);
} VEnt;

typedef struct Elem {
    char pad0[12];
    u16 h;
    char padE[2];
    const VEnt *vtbl;
} Elem;

typedef struct Obj {
    u8 cur;
    char pad1[91];
    Elem elem[22];
    const void *vtbl;
} Obj;

extern const char D_003B66E0[];
extern void FUN_0017c7e8(void *p);

void ThreadSystem_LevelScriptFunction_22_destroy(Obj *self, s32 flags) {
    Elem *p;

    self->vtbl = D_003B66E0;
    if (self->elem != 0) {
        for (p = self->elem + 22; self->elem != p;) {
            p--;
            p->vtbl[1].fn((char *)p + p->vtbl[1].delta, 0);
        }
    }
    if (flags & 1) {
        FUN_0017c7e8(self);
    }
}
