#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7F80, 4");
asm(".extern D_003F7FF4, 4");

typedef struct Voice69b340 {
    char name[0x28];
    s8 used;
} Voice69b340;

typedef struct Group69b340 {
    s32 min;
    s32 max;
    s32 count;
    s32 timer;
    s32 unk10;
    s32 unk14;
    Voice69b340 voices[16];
} Group69b340;

extern s32 D_003F7278;
extern s32 D_003F7FF4;
extern f32 D_003F7F80;
extern s32 D_0069B284;
extern Group69b340 D_0069B340[];

extern s32 stream_state(s32);
extern s32 stream_flags(s32);
extern f32 FUN_00106e20(s32, s32);
extern void stream_set_volume(s32, f32);
extern void FUN_001a1318(s32, const char *, s32);

static inline s32 rand16(void) {
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (u32) D_003F7278 >> 16;
}

static inline f32 min_f(f32 a, f32 b) {
    f32 r;

#ifdef __mips__
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
#else
    r = a < b ? a : b;
#endif
    return r;
}

JLH_ASSERT_SIZE(Group69b340, 0x2A8);

void FUN_001a4b80(void) {
    s32 g;

    if ((stream_state(1) & 0x20) != 0 || (stream_flags(2) & 0x20) != 0 || (stream_flags(2) & 0x20) != 0) {
        return;
    }
    if (D_0069B284 > 0) {
        return;
    }
    for (g = 0; g < D_003F7FF4; g++) {
        if (D_0069B340[g].timer-- <= 0) {
            s32 avail = 0;
            s32 i;

            D_0069B340[g].timer =
                (D_0069B340[g].min + rand16() * (1.0f / 65536.0f) * (D_0069B340[g].max - D_0069B340[g].min)) * 60.0f;
            for (i = 0; i < D_0069B340[g].count; i++) {
                if (D_0069B340[g].voices[i].used == 0) {
                    avail++;
                }
            }
            if (avail != 0) {
                s32 pick = rand16() % avail;
                s32 k;
                f32 vol;

                for (k = 0; k < D_0069B340[g].count - 1; k++) {
                    if (D_0069B340[g].voices[k].used == 0) {
                        pick--;
                        if (pick < 0) {
                            break;
                        }
                    }
                }
                vol = FUN_00106e20(D_0069B340[g].unk10, D_0069B340[g].unk14);
                stream_set_volume(2, vol * min_f(1.0f, D_003F7F80 + D_003F7F80) * 0.6f);
                FUN_001a1318(2, D_0069B340[g].voices[k].name, 0x80);
                if (avail < 2) {
                    s32 j;

                    for (j = 0; j < D_0069B340[g].count; j++) {
                        D_0069B340[g].voices[j].used = 0;
                    }
                }
                D_0069B340[g].voices[k].used = 1;
            }
        }
    }
}
