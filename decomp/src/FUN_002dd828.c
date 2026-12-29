#include "../include/function_names.h"
typedef int s64 __attribute__((mode(DI)));
typedef struct Sub { char pad[0x64]; int f64; char pad2[0x120]; int f188; } Sub;
typedef struct Self {
    char pad[0x488];
    int f488;
    int pad48c;
    int f490;
    int pad494;
    int f498;
    char pad49c[0x6C];
    Sub *f508;
    Sub *f50C;
} Self;
extern char D_003E79C0[];
void FUN_002cc798(Self *);
void FUN_002cb4d0(Self *);
void FUN_002cae10(Self *, char *);
s64 actor_get_flags(Self *);
void FUN_00188fd0(Self *, s64);

void FUN_002dd828(Self *self) {
    self->f488 = 0xF;
    self->f490 = 0;
    FUN_002cb4d0(self);
    FUN_002cae10(self, D_003E79C0);
    FUN_002cc798(self);
    self->f498 = 0;
    if (self->f508) {
        self->f508->f188 = 1;
    }
    self->f50C->f64 = 0;
    FUN_00188fd0(self, actor_get_flags(self) & ~0x200);
}
