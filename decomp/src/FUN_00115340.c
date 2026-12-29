#include "../include/function_names.h"
#include "../include/common.h"

/* Desenha "Carregando" no centro, com brilho subindo e reticências animadas. */
extern void text_batch_begin(void *, s32, u32, s32);
extern u16 *FUN_001aea70(char *);
extern s32 FUN_00148758(u16 *);
extern s32 FUN_0014df28(void *, u16 *, s32);
extern void FUN_0014d788(s32, s32, s32);
extern s32 FUN_0019c588(void);
extern s32 FUN_0014f820(void);
extern s32 screen_width(void);
extern s32 FUN_0014ddb0(void *, u16 *, s32);
extern void FUN_0014e6b8(s32, s32, u16 *, s32);
extern void text_batch_end(void);

asm(".extern D_003F6F04, 4");
asm(".extern D_003F6ED8, 4");
extern f32 D_003F6F04;
extern s32 D_003F6ED8, D_003F7370;
extern void *D_003F7580;
extern char D_003C9EE8[];

void FUN_00115340(void) {
    u16 *text;
    s32 len, y, x, n;
    f32 f;

    f = D_003F6F04;
    if (f < 128.0f) {
        D_003F6F04 = f + 4.266667f;
    }
    if (D_003F6F04 > 128.0f) {
        D_003F6F04 = 128.0f;
    }
    text_batch_begin(D_003F7580, 5, 0x80808080, -1);
    text = FUN_001aea70(D_003C9EE8);
    len = FUN_00148758(text);
    n = (D_003F7370 - D_003F6ED8) / 20 % 3 - 3;
    len += n;
    FUN_0014df28(D_003F7580, text, 1000000);
    FUN_0014d788(((s32)D_003F6F04 << 24) | 0x5E6C, -1, 0);
    y = FUN_0019c588();
    y -= FUN_0014f820() * 3;
    x = screen_width();
    x -= FUN_0014ddb0(D_003F7580, text, FUN_00148758(text));
    FUN_0014e6b8(x / 2, y, text, len);
    text_batch_end();
}
