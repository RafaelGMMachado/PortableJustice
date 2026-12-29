#include "../include/function_names.h"
#include "../include/common.h"
#include "../include/ee_abi.h"
#include "../include/ee_abi.h"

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

extern s32 player_is_present(s32);
extern void FUN_00164e10(s32);
extern void *FUN_0017b380(s32);
extern void *Player_construct_001c0d30(void *, BYREF(Vec1c93f8), s16, s32);
extern Vec1c93f8 FUN_00182c38(BYREF(Vec1c93f8), s32, s32, s32, s32);
extern s32 FUN_001ccca8(s32);
extern s64 actor_get_flags(void *);
extern void FUN_001cccc8(s32);
extern signed char player_pad_index(s32);
extern void FUN_001cce40(void);
extern void players_refresh_lists(void);
extern s32 FUN_0010a5e8(void *);
extern void FUN_001097c0(void *, s32, s32, s32);
extern void FUN_001099e0(void *);
extern void FUN_00117160(s32, s32);
extern void FUN_0012d858(Poly1c93f8 *, s32, s32);

static inline void vcall21(Poly1c93f8 *p, s32 a) {
    VEnt *e = &p->vtable[21];

    ((void (*)(void *, s32)) e->fn)((char *) p + e->delta, a);
}

void FUN_001c93f8(s32 index, BYREF_PARAM(Vec1c93f8, pos), s16 angle, s32 col, s32 row) { BYREF_LOCAL(Vec1c93f8, pos)
    s32 other;

    D_003FAC30[index] = 180;
    if (player_is_present(index) != 0) {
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
        Player_construct_001c0d30(FUN_0017b380(0x838), BYREF_ARG(pos), angle, index);
    } else {
        Player_construct_001c0d30(FUN_0017b380(0x838), BYREF_ARG(FUN_00182c38(BYREF_ARG(pos), row * 12, col * 12, 0, 0)), angle, index);
    }
    other = (index + 1) % 2;
    if (D_003FABF0 == 1) {
        if (FUN_001ccca8(other) == 0 && D_006C2D60[other].unk6C != 0
            && (actor_get_flags(D_006C2D60[other].unk6C) & 0x800000) == 0) {
            FUN_001cccc8(index);
        } else if (player_pad_index(index) != 0) {
            FUN_001cce40();
        }
    }
    D_003F7D58 = 1;
    players_refresh_lists();
    if (D_003F7D52 != 0 && player_is_present(index) != 0) {
        FUN_001097c0(D_003FABF8, 0, 0, FUN_0010a5e8(D_003FABF8));
    }
    FUN_001099e0(D_003FABF8);
    if (D_003F7D52 != 0 && player_is_present(index) != 0) {
        FUN_00117160(4, 0);
    }
    FUN_0012d858(D_006C2D60[index].unk6C, 0x3C, 0);
}
