/* Pausa (pitch 0) e retoma as vozes da SPU2 junto com a pausa do jogo. */
#include "../include/function_names.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;

typedef struct {
    s8 core;
    s8 voice;
} VoiceMap;

typedef struct {
    s32 f0;
    u16 flags;
    u16 f6;
    s32 f8;
    s32 pitch;
    s32 f10;
} Voice;

extern VoiceMap D_003A5C68[];
extern Voice D_006979D8[];
extern s8 D_003F7FBC;
asm(".extern D_003F7FBC, 1");

s32 game_is_paused(void);
void FUN_001a0c90(s32 cmd, s32 reg, s32 value);
void stream_stop(s32);

static inline s32 voiceReg(s32 i) {
    return D_003A5C68[i].core | (D_003A5C68[i].voice << 1);
}

void FUN_001a23c8(void) {
    s32 i;

    if (game_is_paused() && !D_003F7FBC) {
        for (i = 0; i < 43; i++) {
            Voice *v = &D_006979D8[i];
            if ((v->flags & 5) && !(v->flags & 8)) {
                FUN_001a0c90(1, voiceReg(i) | 0x200, 0);
                v->flags |= 2;
            }
        }
        stream_stop(1);
        D_003F7FBC = 1;
    }
    if (!game_is_paused() && D_003F7FBC) {
        for (i = 0; i < 43; i++) {
            Voice *v = &D_006979D8[i];
            if (v->flags & 2) {
                FUN_001a0c90(1, voiceReg(i) | 0x200, D_006979D8[i].pitch);
                v->flags &= ~2;
            }
        }
        D_003F7FBC = 0;
    }
}
