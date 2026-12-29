/* FUN_001099e0: atualizacao por estado (flags globais habilitam, depois despacha pelo estado). */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct {
    char pad0[0x34];
    s32 state;              /* 0x34 */
    char pad38[0x48 - 0x38];
    s32 f48;                /* 0x48 */
    char pad4C[0x5C - 0x4C];
    s32 f5C;                /* 0x5C */
} Obj;

extern s32 D_003FAC48;
extern s8 D_003F78C9;
extern s32 D_003F7368;
extern s32 D_003F7870;
extern s32 D_003F6ECC;
extern s8 D_003F78C8;
extern s32 D_003F7874;
extern char D_003C99B8[];
extern char D_003C99D8[];

extern s32 game_is_paused(void);
extern s32 FUN_001c96c0(void);
extern s32 FUN_0014fd40(void);
extern void debug_print(s32 level, const char *msg, ...);
extern void camera_debug_control(Obj *self);
extern void FUN_0010b060(Obj *self);
extern void FUN_0010b608(Obj *self);
extern void FUN_0010d208(Obj *self);
extern void FUN_0010d370(Obj *self);
extern void FUN_0010d888(Obj *self);
extern void FUN_0010ddb8(Obj *self);
extern void FUN_0010e250(Obj *self);
extern void FUN_0010e608(Obj *self);

void FUN_001099e0(Obj *self) {
    s32 state;

    if (D_003FAC48 != 0) {
        return;
    }
    D_003F78C9 = 0;
    if (game_is_paused() != 0 || D_003F7368 == 0 || D_003F7870 != 0 || D_003F6ECC != 0 || D_003F78C8 != 0 ||
        D_003F7874 != 0 || FUN_001c96c0() != 0 || FUN_0014fd40() != 0) {
        self->f5C = 0;
    } else {
        self->f5C = 1;
    }
    state = self->state;
    if (state == 1 || self->f48 != 0) {
        if (self->f48 == 1) {
            debug_print(2, D_003C99B8);
        }
        FUN_0010b060(self);
        if (self->f48 == 1 && self->state != self->f48) {
            debug_print(2, D_003C99D8);
            self->f48 = 2;
        }
    } else if (state == 7) {
        FUN_0010b608(self);
    } else if (state >= 8 && state <= 10) {
        camera_debug_control(self);
    } else if (state == 2) {
        FUN_0010d208(self);
    } else if (state == 3) {
        FUN_0010d370(self);
    } else if (state == 11) {
        FUN_0010d888(self);
    } else if (state == 4) {
        FUN_0010e608(self);
    } else if (state == 5) {
        FUN_0010ddb8(self);
    } else if (state == 6) {
        FUN_0010e250(self);
    }
}
