#include "../include/function_names.h"
typedef unsigned short u16; typedef int s32;
struct B { s32 f0; s32 f4; s32 f8; u16 fC; u16 fE; s32 f10; s32 f14; s32 f18; s32 f1C; char data[0x20]; };
struct R { u16 f0; char pad2[2]; u16 f4; char pad6[10]; s32 f10; s32 f14; char pad18[8]; s32 f20; struct B *f24; char pad28[8]; struct B *f30; };
extern char D_00667880[];
struct B *FUN_0017cbf8(void *);
void *lib_memset(void *, s32, s32);
s32 FUN_00192ab8(struct R *, s32, s32, s32);

s32 FUN_00192d98(struct R *r) {
    struct B *b = FUN_0017cbf8(D_00667880);
    r->f20 = 0;
    if (!b) return 0;
    {
        s32 v;
        b->fC = r->f0;
        b->fE = r->f4;
        b->f14 = 0;
        b->f18 = 0;
        lib_memset(b->data, 0, 0x20);
        b->f1C = 0;
        b->f4 = 0;
        v = FUN_00192ab8(r, r->f10, r->f10, r->f14);
        b->f8 = v;
        b->f0 = b->f4 + v;
        b->f10 = r->f10;
        r->f30 = b;
        r->f24 = b;
        return 1;
    }
}
