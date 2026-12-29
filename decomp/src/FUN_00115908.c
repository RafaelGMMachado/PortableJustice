/* FUN_00115908: desenha um texto e o rodape centralizados, com o brilho subindo. */
#include "../include/function_names.h"
#include "../include/common.h"

extern void text_batch_begin(void *, s32, u32, s32);
extern s32 FUN_00148758(u16 *);
extern void FUN_0014d788(s32, s32, s32);
extern s32 FUN_0019c588(void);
extern s32 FUN_0014f820(void);
extern s32 screen_width(void);
extern s32 FUN_0014ddb0(void *, u16 *, s32);
extern void FUN_0014e6b8(s32, s32, u16 *, s32);
extern void text_batch_end(void);

asm(".extern D_003F6F00, 4");
asm(".extern D_003F6F04, 4");
extern f32 D_003F6F00;
extern f32 D_003F6F04;
extern void *D_003F7580;
extern void *D_003F7584;
extern s32 D_003FA980;
extern u16 D_003A5310[];

static inline s32 half(s32 a, s32 w) {
    return a / 2 - (w >> 1);
}

void FUN_00115908(u16 *text) {
    s32 len, x;
    f32 f;

    if (D_003F7584 != 0) {
        text_batch_begin(D_003F7584, 5, 0x80000000, -1);
        len = FUN_00148758(text);
        x = FUN_0019c588();
        x -= FUN_0014f820() * 2;
        D_003FA980 = x;
        if (D_003F6F00 < 128.0f) {
            D_003F6F00 += 4.266667f;
        }
        if (D_003F6F00 > 128.0f) {
            D_003F6F00 = 128.0f;
        }
        f = D_003F6F04;
        if (f < 128.0f) {
            D_003F6F04 = f + 4.266667f;
        }
        if (D_003F6F04 > 128.0f) {
            D_003F6F04 = 128.0f;
        }
        x = half(screen_width(), FUN_0014ddb0(D_003F7584, text, len));
        FUN_0014d788(((s32)D_003F6F00 << 24) | 0x665B43, -1, 0);
        FUN_0014e6b8(x, D_003FA980, text, len);
        text_batch_end();
        text_batch_begin(D_003F7580, 5, 0x80000000, -1);
        FUN_0014d788(((s32)D_003F6F04 << 24) | 0x5E6C, -1, 0);
        {
            s32 y2 = FUN_0019c588();
            s32 x2;

            y2 -= FUN_0014f820() * 3;
            x2 = screen_width();
            x2 -= FUN_0014ddb0(D_003F7580, D_003A5310, FUN_00148758(D_003A5310));
            FUN_0014e6b8(x2 / 2, y2, D_003A5310, 1000000);
        }
        text_batch_end();
    }
}
