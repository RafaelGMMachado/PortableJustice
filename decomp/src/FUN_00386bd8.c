#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef unsigned short u16;
typedef int s32;

typedef struct Elem {
    char pad0[12];
    u16 h;
    char padE[2];
    const void *vtbl;
} Elem;

typedef struct Obj {
    u8 cur;
    char pad1[91];
    Elem elem[22];
    const void *vtbl;
} Obj;

extern const char D_003B66E0[];
extern const char D_003B1948[];
extern void ScriptFunction_construct_0019d000(Elem *e);
extern void FUN_00386528(Obj *self);

static inline void elem_init(Elem *e) {
    e->vtbl = D_003B1948;
    ScriptFunction_construct_0019d000(e);
    e->h = 0;
}

Obj *ThreadSystem_LevelScriptFunction_22_construct(Obj *self) {
    Elem *e;
    s32 n;

    self->cur = 0;
    self->vtbl = D_003B66E0;
    e = self->elem;
    n = 21;
    do {
        elem_init(e);
        n--;
        e++;
    } while (n != -1);
    FUN_00386528(self);
    return self;
}
