#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    u32 unk0[3];
    u32 pressed; /* 0x0C */
    u32 held;    /* 0x10 */
    u32 combo;   /* 0x14 */
    u32 unk18[8];
} Pad;

asm(".extern D_003FA100, 4");
asm(".extern D_003FA104, 4");
extern s8 D_003F798C;
extern s32 D_003FABF0; /* number_of_human_players: Numero de jogadores HUMANOS (1 / 2): 2 so com o 2o controle jogando; volta a 1 se o player 2 desconectar | Number of human players; 1 = one player (also when player 2 disconnects and the AI takes over); 2 = two players */
extern s32 D_003FA100;
extern s32 D_003FA104;
extern s32 D_003FA174;
extern s32 D_003FA230;
extern s8 D_003FA818;
extern Pad *pad_input(s32);
extern signed char player_pad_index(s32);
extern s32 FUN_00329018(s32);

s32 FUN_00329278(void) {
    s32 i;
    s32 id;
    s32 j;
    s32 c;
    Pad pad;

    if (D_003FA174 != -1) {
        if (D_003FABF0 == 1) {
            return FUN_00329018(D_003FA174);
        }
        if (D_003FABF0 == 2) {
            if (D_003FA818 == D_003FABF0 && D_003F798C != 0) {
                for (j = 0; j < 2; j++) {
                    c = player_pad_index(j);
                    if (c == D_003FA230) {
                        if (pad_input(j)->held & 0x800) {
                            return c == 0 ? 0xE600 : 0xA600;
                        }
                    }
                }
            } else if (D_003FA818 == 3 || D_003FA818 == 1) {
                for (i = 0; i < 2; i++) {
                    id = player_pad_index(i);
                    pad = *pad_input(i);
                    if (pad.combo & 0x101000) {
                        return id == 0 ? 0x1C00 : 0x7000;
                    }
                    if (pad.combo & 0x204000) {
                        return id == 0 ? 0x1E00 : 0x6400;
                    }
                    if (pad.combo & 0x408000) {
                        return id == 0 ? 0x200 : 0x6800;
                    }
                    if (pad.combo & 0x802000) {
                        return id == 0 ? 0x400 : 0x6C00;
                    }
                    if (pad.held & 0x800) {
                        return id == 0 ? 0xE600 : 0xA600;
                    }
                    if (pad.held & 0x100) {
                        return id == 0 ? 0xCA00 : 0x8A00;
                    }
                    if (pad.held & 0x80) {
                        return id == 0 ? 0xF000 : 0xB000;
                    }
                    if (pad.held & 0x40) {
                        return id == 0 ? 0xC200 : 0x8200;
                    }
                    if (pad.held & 0x10) {
                        return id == 0 ? 0xC400 : 0x8400;
                    }
                    if (pad.held & 0x20) {
                        return id == 0 ? 0xF200 : 0xB200;
                    }
                    if (id == 0) {
                        if (D_003FA100 != 0) {
                            if (!(pad.pressed & 8)) {
                                D_003FA100 = 0;
                                return 0xE800;
                            }
                        } else if (pad.pressed & 8) {
                            D_003FA100 = 1;
                            return 0xE400;
                        }
                    } else {
                        if (D_003FA104 != 0) {
                            if (!(pad.pressed & 8)) {
                                D_003FA104 = 0;
                                return 0xA800;
                            }
                        } else if (pad.pressed & 8) {
                            D_003FA104 = 1;
                            return 0xA400;
                        }
                    }
                }
            } else {
                return FUN_00329018(D_003FA174);
            }
        }
    }
    return 0;
}
