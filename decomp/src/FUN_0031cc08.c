#include "../include/function_names.h"
#include "../include/common.h"

/* Vibração do controle: desconta os tempos dos dois motores e manda ao controle quando algo muda. */
typedef struct Pad {
    char p0[0x28];
    s32 smallTime;  /* 0x28 */
    s32 bigTime;
    f32 force;      /* 0x30 */
    f32 decay;
} Pad;
typedef struct Sent { s32 big, small; } Sent;

extern Pad *pad_input(s32);
extern void FUN_0031cde8(s32, s32 *, s32 *);
extern s32 scePadSetActDirect(s32, s32, u8 *);

asm(".extern D_003F9EB0, 2");
extern u8 D_003FBF60[6];
extern Sent D_006D1140[];
extern s8 D_003F9EB0[2];

void pad_vibrate(s32 port, s32 dt) {
    if (pad_input(port)->smallTime > 0) {
        D_003FBF60[0] = 1;
        pad_input(port)->smallTime -= dt;
    } else {
        D_003FBF60[0] = 0;
    }
    if (pad_input(port)->force > 0.0f) {
        pad_input(port)->force -= pad_input(port)->decay * dt;
        if (pad_input(port)->force < 0.0f) {
            pad_input(port)->force = 0.0f;
        }
    }
    if (pad_input(port)->bigTime > 0) {
        D_003FBF60[1] = (s32)(pad_input(port)->force * 255.0f);
        pad_input(port)->bigTime -= dt;
    } else {
        D_003FBF60[1] = 0;
    }
    if (D_003FBF60[0] != D_006D1140[port].small || D_003FBF60[1] != D_006D1140[port].big) {
        s32 p, slot;
        D_006D1140[port].small = D_003FBF60[0];
        D_006D1140[port].big = D_003FBF60[1];
        FUN_0031cde8(port, &p, &slot);
        if (slot < D_003F9EB0[p]) {
            scePadSetActDirect(p, slot, D_003FBF60);
        }
    }
}
