#include "../include/function_names.h"
typedef int s32;
typedef unsigned int u32;

struct Pad {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u32 unkC;
    /* 0x10 */ u32 unk10;
    /* 0x14 */ u32 unk14;
    /* 0x18 */ s32 rest[8];
};

struct Pad *pad_input(s32 arg0);

asm(".extern D_003FA0FC, 4");
asm(".extern D_003FA100, 4");
asm(".extern D_003FA104, 4");

extern s32 D_003FA0FC;
extern s32 D_003FA100;
extern s32 D_003FA104;

static inline s32 pick(s32 a, s32 b) {
    return D_003FA0FC == 1 ? b : a;
}

s32 FUN_00329018(s32 arg0) {
    struct Pad pad = *pad_input(arg0);

    if (pad.unk14 & 0x101000) return pick(0x1C00, 0x7000);
    if (pad.unk14 & 0x204000) return pick(0x1E00, 0x6400);
    if (pad.unk14 & 0x408000) return pick(0x200, 0x6800);
    if (pad.unk14 & 0x802000) return pick(0x400, 0x6C00);
    if (pad.unk10 & 0x800) return pick(0xE600, 0xA600);
    if (pad.unk10 & 0x100) return pick(0xCA00, 0x8A00);
    if (pad.unk10 & 0x80) return pick(0xF000, 0xB000);
    if (pad.unk10 & 0x40) return pick(0xC200, 0x8200);
    if (pad.unk10 & 0x10) return pick(0xC400, 0x8400);
    if (pad.unk10 & 0x20) return pick(0xF200, 0xB200);

    if (D_003FA100) {
        if (D_003FA0FC == 0 && !(pad.unkC & 8)) {
            D_003FA100 = 0;
            return 0xE800;
        }
    } else {
        if (D_003FA0FC == 0 && (pad.unkC & 8)) {
            D_003FA100 = 1;
            return 0xE400;
        }
    }
    if (D_003FA104) {
        if (D_003FA0FC == 1 && !(pad.unkC & 8)) {
            D_003FA104 = 0;
            return 0xA800;
        }
    } else {
        if (D_003FA0FC == 1 && (pad.unkC & 8)) {
            D_003FA104 = 1;
            return 0xA400;
        }
    }
    return 0;
}
