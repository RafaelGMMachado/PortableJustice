#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
struct V { s32 a, b, c; };
struct N {
    /* 0x00 */ struct N *next;
    /* 0x04 */ struct N *prev;
    /* 0x08 */ s8 unk8;
    /* 0x09 */ char pad9[1];
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ char pad1A[2];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
};
void FUN_00173128(struct N *a0);

void BrainiacLightningBallEffect_v2(char *o, struct V *p) {
    struct V v = *p;
    struct N *n = (struct N *)(o + 0x18);
    *(struct V *)(o + 0x48) = v;
    n->unk1C = 72.0f;
    n->unk20 = 0.00019290124f;
    n->unk24 = 72.0f;
    n->unkA = 0x8C;
    n->unk28 = 0.00019290124f;
    n->unkC = 0x8C;
    n->unkE = 0xC8;
    n->unk2C = 1.0f;
    n->unk10 = 0x23;
    n->unk12 = 0x8C;
    n->unk14 = 0x8C;
    n->unk16 = 0xC8;
    n->unk8 = 0;
    n->unk18 = 0x23;
    FUN_00173128(n);
}
