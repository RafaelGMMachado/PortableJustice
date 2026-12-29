#include "../include/function_names.h"
#include "../include/common.h"

asm(".extern D_003F7964, 4");
asm(".extern D_003F7960, 4");
asm(".extern D_003F78F8, 4");
asm(".extern D_003F78FC, 4");
asm(".extern D_003F7928, 4");

typedef struct {
    s16 w;
    s16 h;
} Img;

typedef struct {
    void *obj;
} Handle;

extern s32 D_003F7964;
extern s32 D_003F7960;
extern Img *D_003F78F8;
extern Img *D_003F78FC;
extern f32 D_003F7928;
extern s32 D_003F7588;
extern s16 D_003FAD52;
extern s8 D_003FAD4C;
extern s32 D_003FAD58;
extern Handle D_003FBB98;
extern char D_003F79C8[8];

extern s32 FUN_0019c588(void);
extern s32 FUN_0014fd40(void);
extern s32 game_is_paused(void);
extern s32 card_command(s32, s32, s32);
extern s32 FUN_0019a030(void);
extern s32 FUN_0019c1a0(s32);
extern s32 FUN_0019c1c8(s32);
extern void *handle_target(Handle *);
extern s64 actor_get_flags(void *);
extern void FUN_001afa90(Img *, f32, f32, f32, f32, f32, s32, u32);
extern void text_batch_begin(s32, s32, u32, s32);
extern s32 screen_width(void);
extern void *FUN_001aea70(char *);
extern s32 FUN_0014f120(s32, s32, void *, s32, s32, s32, s32);
extern void text_batch_end(void);

static inline s32 half(s32 v) { return v / 2; }
static inline s32 hgt(s32 h) { return h * 2 + 7; }

void FUN_00169dd8(void)
{
    s32 pressed;
    s32 alpha;
    s32 x;
    s32 y;
    
    if (D_003F7964 <= 0) {
        D_003F7964 = FUN_0019c588();
    }
    if (FUN_0014fd40() != 0) {
        return;
    }
    if (game_is_paused() != 0) {
        return;
    }
    pressed = card_command(20, 0, 0) != 0;
    if (FUN_0019a030() < 0) {
        D_003FAD52 = 0;
        pressed = 0;
    }
    if (D_003FAD52 == 0 && !pressed) {
        return;
    }
    alpha = 255;
    if (!pressed && D_003FAD52 < 60) {
        alpha = (s32)((f32)D_003FAD52 / 60.0f * 255.0f);
    }
    x = FUN_0019c1a0(320) - (D_003F78F8->w >> 1);
    y = FUN_0019c588() - D_003F78F8->h - FUN_0019c1c8(8);
    if (D_003FBB98.obj != 0) {
        if (!(actor_get_flags(handle_target(&D_003FBB98)) & 0x80)) {
            y = D_003F7960 - D_003F78F8->h - FUN_0019c1c8(8);
        }
    }
    alpha = (alpha / 2) << 24;
    FUN_001afa90(D_003F78FC, (f32)(x + (D_003F78F8->w >> 1)), (f32)(y + (D_003F78F8->h >> 1)), D_003F7928, 1.0f, 499.0f, 6, alpha | 0x808080);
    FUN_001afa90(D_003F78F8, (f32)(x + (D_003F78F8->w >> 1)), (f32)(y + (D_003F78F8->h >> 1)), 0.0f, 1.0f, 500.0f, 6, alpha | 0x808080);
    D_003F7928 += 6.0f;
    if (D_003F7928 > 360.0f) {
        D_003F7928 = 0.0f;
    }
    if (D_003FAD4C < 3 && D_003FAD58 == 0) {
        s32 h;

        text_batch_begin(D_003F7588, 5, alpha | 0x665B43, -1);
        h = FUN_0014f120(screen_width() / 2, y - 7, FUN_001aea70(D_003F79C8), 300, -100, 800, 15);
        text_batch_end();
        D_003F7964 = y - hgt(h);
    } else {
        D_003F7964 = y;
    }
    D_003FAD52--;
    if (pressed && D_003FAD52 < 60) {
        D_003FAD52 = 60;
    }
    if (D_003FAD52 == 0) {
        D_003FAD4C++;
    }
}
