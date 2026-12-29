#include "../include/function_names.h"
#include "../include/common.h"

/* Quadro do vídeo em tela cheia: começa a tocar, deixa pular com botão e desenha a dica no canto. */
typedef struct Img { s16 w, h; } Img;
typedef struct Pad { u16 buttons; u16 h2; u8 b4[4]; } Pad;

extern void FUN_00147c80(u32, s32);
extern void display_end_frame(s32, s32);
extern s32 menu_movie_play(char *);
extern void menu_movie_set_volume(f32);
extern s32 menu_movie_is_playing(void);
extern void FUN_0031c5d8(s32);
extern void FUN_0011afd0(void);
extern s32 lib_strcmp(const char *, const char *);
extern s32 pad_read(s32, Pad *);
extern void *lib_memset(void *, s32, u32);
extern Img *lump_get_entry(char *, char *, s32);
extern s32 FUN_0031c488(void);
extern s32 screen_safe_right(void);
extern s32 FUN_0019c588(void);
extern s32 FUN_0019c1c8(s32);
extern void FUN_001b3450(Img *, s32, s32, s32, u32);
extern void FUN_001196a0(void);

asm(".extern D_003F7178, 4");
asm(".extern D_003F717C, 4");
asm(".extern D_003F7180, 4");
asm(".extern D_003F7184, 4");
asm(".extern D_003F7188, 4");
asm(".extern D_003FA9B0, 4");
extern s32 D_003F7178, D_003F717C, D_003F7180, D_003F7184, D_003F7188;
extern s8 D_003F8534;
extern s32 D_003F72B4;
extern f32 D_003FA9B0;
extern u32 D_003FA9AC;
extern Pad D_003FA9B8;
extern s8 D_003FAF90[2];
extern s32 D_003FABF0;
extern char D_00575A21[], D_003A5470[], D_003F7190[], D_003F71A0[], D_003CA580[], D_003F71A8[];

void FUN_00119418(void) {
    s32 i, n;

    if (D_003F7178 != 0) {
        D_003F8534 = 0;
        D_003F7188++;
        if (D_003F717C != 0) {
            D_003F72B4 = 10;
            for (i = 0; i < 5; i++) {
                FUN_00147c80(0x80000000, 0);
                display_end_frame(0, 0);
            }
            menu_movie_play(D_003A5470);
            menu_movie_set_volume(D_003FA9B0);
            D_003F717C = 0;
        }
        FUN_00147c80(0, 0);
        if (menu_movie_is_playing() == 0) {
            display_end_frame(0, 0);
            FUN_001196a0();
            return;
        }
        FUN_0031c5d8(0);
        FUN_0011afd0();
        if (D_003F7180 != 0 && D_003F7188 > 120) {
            if (lib_strcmp(D_00575A21, D_003F7190) == 0 || lib_strcmp(D_00575A21, D_003F71A0) == 0) {
                n = 2;
            } else {
                n = D_003FABF0;
            }
            for (i = 0; i < n; i++) {
                pad_read(D_003FAF90[i], &D_003FA9B8);
                if (D_003FA9B8.buttons & D_003FA9AC) {
                    D_003F7184 = 1;
                    display_end_frame(0, 0);
                    FUN_001196a0();
                    return;
                }
            }
            lib_memset(&D_003FA9B8, 0, 8);
        }
        if (lib_strcmp(D_00575A21, D_003F7190) == 0) {
            Img *img = lump_get_entry(D_003CA580, D_003F71A8, 1);
            if (FUN_0031c488() == 720) {
                s32 x = screen_safe_right() - img->w - 15;
                FUN_001b3450(img, x, FUN_0019c588() - img->h - 10, 6, 0x20FFFFFF);
            } else {
                s32 x = screen_safe_right() - img->w;
                s32 y = FUN_0019c588();
                FUN_001b3450(img, x, y - img->h - FUN_0019c1c8(30), 6, 0x20FFFFFF);
            }
        }
        display_end_frame(0, 0);
    }
}
