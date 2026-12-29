/* Se (D_003F736C - unk4) >= 12: na 1a vez sorteia (LCG) a chamada FUN_001df2f0(unk18, 6); sempre chama
   FUN_001d8b80. O significado dos campos é desconhecido. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;

typedef struct {
    u8 pad0[0x568];
    u8 sink[4];
} Owner1E4B80;

typedef struct {
    /* 0x00 */ Owner1E4B80 *owner;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 pad8[0x10];
    /* 0x18 */ void *unk18;
    /* 0x1C */ s32 unk1C;
} Obj1E4B80;

void FUN_001df2f0(void *unk18, s32 arg1);       /* extern */
void PlayerStateKnockBack_v3(void *sink, void *event);     /* extern */
extern u32 D_003F7278;
extern s32 D_003F736C;

static inline f32 rand_unit(void) {
    u32 seed = D_003F7278 * 0x19660D + 0x3C6EF35F;

    D_003F7278 = seed;
    return (f32)(s32)(seed >> 16) * (1.0f / 65536.0f);
}

void PlayerBotStateKnockBack_v3(Obj1E4B80 *self, void *event) {
    if (D_003F736C - self->unk4 >= 12) {
        if (self->unk1C == 0) {
            if (rand_unit() < 0.75f) {
                FUN_001df2f0(self->unk18, 6);
            }
        }
        self->unk1C = 1;
    }
    PlayerStateKnockBack_v3(self->owner->sink, event);
}
