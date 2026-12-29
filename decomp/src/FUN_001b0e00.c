/* Desenha uma moldura de 9 partes (4 cantos, 4 bordas repetidas e miolo). Compilada com -O2 -G8
   (linha no function_flags.tsv). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct { s16 w, h; } Tex;
typedef struct {
    char *base;                  /* 0x00 */
    char *n[9];                  /* 0x04.. */
    char pad[0x58 - 0x28];
    s32 alpha;                   /* 0x58 */
} Frame;

extern Tex *lump_get_entry(char *base, char *name, s32 mode);
extern void sprite_draw(void *tex, s32 x, s32 y, s32 a3, s32 a4);
extern void sprite_draw_clipped(void *tex, s32 x, s32 y, s32 a3, s32 a4, s32 x0, s32 y0, s32 x1, s32 y1, s32 a9, s32 a10);
extern s32 D_003F7318;
extern s32 D_003FAA64;
extern s32 D_003FAA68;
extern char D_003D5668[];
extern char D_003D5678[];
extern char D_003D5688[];
extern char D_003D56A0[];
extern char D_003D56B0[];
extern char D_003D56C8[];
extern char D_003D56D8[];
extern char D_003D56E8[];
extern char D_003D56F8[];
extern char D_003D5708[];

static inline Tex *frame_tex(Frame *f, char *name)
{
    return lump_get_entry(f->base, name, 1);
}

void FUN_001b0e00(s32 x, s32 y, s32 w, s32 h, s32 a4, s32 a5, s32 a6, s32 a7, s32 flag, Frame *fr) {
    Tex *tl;
    void *n2, *n3;
    s32 tw, tw2, th, th2, cw, ch, col;
    void *n1, *n6, *n7, *n4, *n5;
    Tex *tc;
    if (D_003F7318 - ((D_003FAA68 - D_003FAA64) >> 3) < 0xBB8) {
        return;
    }
    if (fr != 0) {
        tl = frame_tex(fr, fr->n[0]);
        n1 = frame_tex(fr, fr->n[1]);
        n2 = frame_tex(fr, fr->n[2]);
        n3 = frame_tex(fr, fr->n[3]);
        n4 = frame_tex(fr, fr->n[4]);
        n5 = frame_tex(fr, fr->n[5]);
        n6 = frame_tex(fr, fr->n[6]);
        n7 = frame_tex(fr, fr->n[7]);
        tc = frame_tex(fr, fr->n[8]);
    } else {
        tl = lump_get_entry(D_003D5668, D_003D5678, 1);
        n1 = lump_get_entry(D_003D5668, D_003D5688, 1);
        n2 = lump_get_entry(D_003D5668, D_003D56A0, 1);
        n3 = lump_get_entry(D_003D5668, D_003D56B0, 1);
        n4 = lump_get_entry(D_003D5668, D_003D56C8, 1);
        n5 = lump_get_entry(D_003D5668, D_003D56D8, 1);
        n6 = lump_get_entry(D_003D5668, D_003D56E8, 1);
        n7 = lump_get_entry(D_003D5668, D_003D56F8, 1);
        tc = lump_get_entry(D_003D5668, D_003D5708, 1);
    }
    th = tl->h;
    th2 = th * 2;
    tw = tl->w;
    tw2 = tw * 2;
    if (h < th2) {
        h = th2;
    }
    if (fr != 0 && fr->alpha > 0) {
        col = (fr->alpha << 24) | (a5 & 0xFFFFFF);
    } else {
        col = a5;
    }
    if (flag == 0) {
        s32 i;
        s32 k;

        sprite_draw(n2, x, y + h - th, a4, a5);
        sprite_draw(n3, x + w - tw, y + h - th, a4, a5);
        sprite_draw(tl, x, y, a4, col);
        sprite_draw(n1, x + w - tw, y, a4, col);
        y = y + 1;
        for (i = 0; i < w - tw2; i += tw) {
            sprite_draw_clipped(n7, (x + i) + tw, y, a4, col, x, y, x + w - tw, y + h - th, 0, 0);
            sprite_draw_clipped(n6, (x + i) + tw, y + h - th, a4, a5, x, y, (a6 == 2) ? x + w - tw + 4 : x + w - tw, y + h, 0, 0);
        }
        for (k = 0; k < h - th2; k += th) {
            sprite_draw_clipped(n4, x, (y + k) + th, a4, a5, x, y, x + w, y + h - th, 0, 0);
            sprite_draw_clipped(n5, x + w - tw, (y + k) + th, a4, a5, x, y, x + w, y + h - th, 0, 0);
        }
    }
    cw = tc->w;
    ch = tc->h;
    if (a7 == 0) {
        s32 i;
        s32 j;
        s32 i2;
        s32 j2;

        if (a6 == 2) {
            s32 ix = tw - 25;
            s32 iy = tw - 26;

            for (j = 0; j <= h - tw2 + 50; j += ch) {
                for (i = 0; i < w - tw2 + 52; i += cw) {
                    sprite_draw_clipped(tc, x + ix + i, y + iy + j, a4, a5, x, y, x + w - ix + 1, y + h - iy, 0, 0);
                }
            }
        } else {
            for (j2 = 0; j2 < h - th2; j2 += ch) {
                for (i2 = 0; i2 < w - tw2; i2 += cw) {
                    sprite_draw_clipped(tc, x + tw + i2, y + th + j2, a4, a5, x, y, x + w - tw, y + h - th, 0, 0);
                }
            }
        }
    }
}
