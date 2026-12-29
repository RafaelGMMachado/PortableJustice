#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7F8C, 4");
asm(".extern D_003F7F7C, 4");

typedef struct Pair1a2690 {
    s32 w[2];
} Pair1a2690;

typedef struct Bit3a5c68 {
    s8 word;
    s8 bit;
} Bit3a5c68;

typedef struct Slot6979d8 {
    s32 unk0;
    u16 unk4;
    char pad6[0xE];
} Slot6979d8;

extern s32 D_003F7F8C;
extern f32 D_003F7F7C;
extern s32 D_003FB098;
extern Bit3a5c68 D_003A5C68[];
extern Slot6979d8 D_006979D8[];

extern s32 menu_movie_is_playing(void);
extern void FUN_001a2540(void);
extern void FUN_001a2330(void);
extern void FUN_001a23c8(void);
extern void stream_update_all(void);
extern void FUN_001a4888(void);
extern void FUN_001a4b80(void);
extern void sound_flush_voices(void);
extern s32 sceSdRemote(s32, s32, s32, s32);
extern s32 stream_flags(s32);
extern void stream_set_volume(s32, f32);
extern void FUN_001a2f90(void);

void FUN_001a2690(void) {
    if (menu_movie_is_playing() == 0) {
        FUN_001a2540();
        FUN_001a2330();
        FUN_001a23c8();
        if ((D_003F7F8C & 3) == 0) {
            stream_update_all();
        }
        FUN_001a4888();
        FUN_001a4b80();
        sound_flush_voices();
        D_003F7F8C++;
        if ((D_003F7F8C & 7) == 1) {
            Pair1a2690 bits;
            Pair1a2690 tmp;
            s32 i;

            tmp.w[0] = sceSdRemote(1, 0x8040, 0x1700, 0);
            tmp.w[1] = sceSdRemote(1, 0x8040, 0x1701, 0);
            bits = tmp;
            for (i = 0; i < 0x2B; i++) {
                if ((bits.w[D_003A5C68[i].word] >> D_003A5C68[i].bit) & 1) {
                    if ((D_006979D8[i].unk4 & 0x10) == 0) {
                        D_006979D8[i].unk4 &= ~4;
                    }
                }
            }
        }
        if ((stream_flags(0) & 0x20) == 0) {
            stream_set_volume(0, D_003F7F7C);
        }
        if (D_003FB098 > 0) {
            D_003FB098--;
        }
        if ((D_003F7F8C & 0xF) == 0) {
            FUN_001a2f90();
        }
    }
}
