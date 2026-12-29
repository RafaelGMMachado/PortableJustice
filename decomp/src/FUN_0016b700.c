#include "../include/function_names.h"
typedef struct Obj {
    char pad0[4];
    float f4;
    float f8;
    unsigned char fC;
    char padD[0x10E - 0xD];
    short f10E;
    char pad110[0x510 - 0x110];
    int f510;
    int f514;
    int f518;
    int f51C;
    int f520;
    float f524;
    unsigned int f528;
    char pad52C[4];
    int f530;
    char pad534[4];
    unsigned char f538;
    char pad539[0x63C - 0x539];
    int f63C;
    int f640;
    float f644;
    float f648;
    const void *vtable;
} Obj;

extern char D_003B6620[];
typedef struct { int n; } G; extern G D_003F79E0;
extern void FUN_0016b9f0(Obj *self, int n);
asm(".extern D_003F79E0, 4");

Obj *HUDMessage_construct(Obj *self)
{
    self->vtable = D_003B6620;
    self->f4 = -1.0f;
    self->f8 = -1.0f;
    self->f510 = 0x32;
    self->f514 = D_003F79E0.n;
    self->f518 = 0;
    self->f520 = 0;
    self->f530 = 0;
    self->f63C = 0;
    self->f640 = 0;
    self->fC = 0;
    self->f10E = 0;
    self->f538 = 0;
    self->f51C = 1;
    self->f524 = 5.0f;
    self->f528 = 0xFF665B43;
    self->f648 = self->f644 = -1.0f;
    FUN_0016b9f0(self, 0x32);
    return self;
}
