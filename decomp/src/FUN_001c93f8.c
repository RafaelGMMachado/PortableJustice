#include "../include/common.h"

typedef struct VEnt {
    s16 delta;
    s16 index;
    void *fn;
} VEnt;

typedef struct Vec1c93f8 {
    f32 x;
    f32 y;
    f32 z;
} Vec1c93f8;

typedef struct Poly1c93f8 {
    VEnt *vtable;
} Poly1c93f8;

typedef struct Player6c2d60 {
    char pad0[0xC];
    f32 unkC;
    f32 unk10;
    char pad14[0x58];
    Poly1c93f8 *unk6C;
    char pad70[0x48];
} Player6c2d60;

extern s16 D_003FAC30[2];
extern Player6c2d60 D_006C2D60[];
extern s32 D_003F7598;
extern s32 D_003FABF0;
extern s8 D_003F7D52;
extern s8 D_003F7D58;
extern void *D_003FABF8;
asm(".extern D_003F7D58, 1");

extern s32 FUN_00181650(s32);
extern void FUN_00164e10(s32);
extern void *FUN_0017b380(s32);
extern void *FUN_001c0d30(void *, Vec1c93f8, s16, s32);
extern Vec1c93f8 FUN_00182c38(Vec1c93f8, s32, s32, s32, s32);
extern s32 FUN_001ccca8(s32);
extern s64 FUN_00188fc8(void *);
extern void FUN_001cccc8(s32);
extern s32 FUN_001cce68(s32);
extern void FUN_001cce40(void);
extern void FUN_00162668(void);
extern s32 FUN_0010a5e8(void *);
extern void FUN_001097c0(void *, s32, s32, s32);
extern void FUN_001099e0(void *);
extern void FUN_00117160(s32, s32);
extern void FUN_0012d858(Poly1c93f8 *, s32, s32);

static inline void vcall21(Poly1c93f8 *p, s32 a) {
    VEnt *e = &p->vtable[21];

    ((void (*)(void *, s32)) e->fn)((char *) p + e->delta, a);
}

void FUN_001c93f8(s32 index, Vec1c93f8 pos, s16 angle, s32 col, s32 row) {
    s32 other;

    D_003FAC30[index] = 180;
    if (FUN_00181650(index) != 0) {
        FUN_00164e10(1);
    }
    if (D_006C2D60[index].unk6C != 0) {
        vcall21(D_006C2D60[index].unk6C, 3);
    }
    if (D_003F7598 != 0) {
        D_006C2D60[index].unkC = D_006C2D60[index].unk10;
    } else {
        D_006C2D60[index].unkC = D_006C2D60[index].unk10 * 0.5f;
    }
    if (col == -1) {
        FUN_001c0d30(FUN_0017b380(0x838), pos, angle, index);
    } else {
        FUN_001c0d30(FUN_0017b380(0x838), FUN_00182c38(pos, row * 12, col * 12, 0, 0), angle, index);
    }
    other = (index + 1) % 2;
    if (D_003FABF0 == 1) {
        if (FUN_001ccca8(other) == 0 && D_006C2D60[other].unk6C != 0
            && (FUN_00188fc8(D_006C2D60[other].unk6C) & 0x800000) == 0) {
            FUN_001cccc8(index);
        } else if (FUN_001cce68(index) != 0) {
            FUN_001cce40();
        }
    }
    D_003F7D58 = 1;
    FUN_00162668();
    if (D_003F7D52 != 0 && FUN_00181650(index) != 0) {
        FUN_001097c0(D_003FABF8, 0, 0, FUN_0010a5e8(D_003FABF8));
    }
    FUN_001099e0(D_003FABF8);
    if (D_003F7D52 != 0 && FUN_00181650(index) != 0) {
        FUN_00117160(4, 0);
    }
    FUN_0012d858(D_006C2D60[index].unk6C, 0x3C, 0);
}
