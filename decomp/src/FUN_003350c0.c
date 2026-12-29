#include "../include/common.h"

struct Node3350c0;

typedef struct Node3350c0 {
    struct O3350c0 *o;
    char pad4[8];
    struct Node3350c0 *next;
} Node3350c0;

typedef struct O3350c0 {
    char pad0[0x58];
    s16 f58;
    s16 f5A;
    char pad5C[4];
    s32 f60;
    char pad64[0xC];
    s64 f70;
    char pad78[0x10];
    Node3350c0 *f88;
    char pad8C[8];
    void *f94;
    char pad98[0x18];
    s32 fB0;
    s32 fB4;
    char fB8[1];
} O3350c0;

extern void FUN_003312e0(O3350c0 *);
extern void FUN_0033b238(void *);
extern void FUN_0017c7e8(void *);
extern void FUN_0033f8d0(void *);
extern void FUN_00332028(O3350c0 *, s32);
extern void FUN_003350c0(O3350c0 *);

void FUN_003350c0(O3350c0 *o) {
    Node3350c0 *n;
    FUN_003312e0(o);
    if (o->f94 != 0) {
        FUN_0033b238(o->f94);
        FUN_0017c7e8(o->f94);
        o->f94 = 0;
    }
    o->fB4 = 1;
    FUN_0033f8d0(o->fB8);
    FUN_00332028(o, 0);
    n = o->f88;
    o->f5A = 0;
    o->f70 = 0;
    o->fB0 = 0;
    o->f60 = 0;
    o->f58 = 0;
    while (n != 0) {
        FUN_003350c0(n->o);
        n = n->next;
    }
}
