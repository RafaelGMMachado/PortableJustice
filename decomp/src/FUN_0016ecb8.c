/* FUN_0016ecb8: desenha uma caixa com titulo (bordas, texto e fundo ladrilhado). Nomes sao hipoteses. */
#include "../include/function_names.h"
#include "../include/common.h"

typedef struct Img {
    s16 w;
    s16 h;
} Img;

typedef struct Box {
    char p0[0x10E];
    u16 text[0x205];        /* 0x10E */
    f32 alpha;              /* 0x518 */
    char p51C[0xC];
    u32 color;              /* 0x528 */
    char p52C[0x288];
    Img *left;              /* 0x7B4 */
    Img *mid;               /* 0x7B8 */
    Img *right;             /* 0x7BC */
} Box;

extern s32 FUN_0019c300(s32);
extern s32 FUN_0019c328(s32);
extern s32 FUN_0014df28(void *, u16 *, s32);
extern void FUN_001b3450(Img *, s32, s32, s32, u32);
extern f32 FUN_00386a60(Box *);
extern s32 FUN_00386a58(Box *);
extern void text_batch_begin(void *, s32, u32, s32);
extern void FUN_0014f0b0(s32, s32, u16 *, s32);
extern void text_batch_end(void);
extern void sprite_draw_clipped(Img *, s32, s32, s32, u32, s32, s32, s32, s32, s32, s32);

void HUDTipMessage_v21(Box *self, s32 x, s32 y, void *font)
{
    u16 *text = self->text;
    s32 minw = FUN_0019c300(0x190);
    s32 w = FUN_0014df28(font, text, 1000000);
    s32 total = (w += FUN_0019c300(0x1A)) + self->left->w + self->right->w;
    s32 half;
    s32 ox = x;

    if (total < minw) {
        w += minw - total;
        total = minw;
    }
    half = total / 2;
    {
        s32 lx = ox - half;
#ifdef __mips__
        asm("" : "=r"(ox) : "0"(x));
#else
        ox = x;
#endif
        FUN_001b3450(self->left, lx, y, 6, ((s32)self->alpha << 24) | 0x808080);
    }
    FUN_001b3450(self->right, x + half - self->right->w, y, 6, ((s32)self->alpha << 24) | 0x808080);
    ox = x;
    {
        s32 ty = FUN_0019c328(0x19);
        u32 c = self->color;
        u32 r = c & 0xFF;
        u32 g = (c >> 8) & 0xFF;
        u32 b = (c >> 16) & 0xFF;
        f32 a = FUN_00386a60(self) / (f32)FUN_00386a58(self) * 128.0f;

        text_batch_begin(font, 6, r | (g << 8) | (b << 16) | ((s32)a << 24), -1);
        FUN_0014f0b0(ox, y + ty, text, 1000000);
    }
    text_batch_end();
    {
        s32 lh;
        s32 mh;
        s32 mw;
        s32 row;

        mw = self->mid->w;
        lh = self->left->h;
        mh = self->mid->h;
        ox = ox - half + self->left->w;

        for (row = 0; row < lh; row += mh) {
            s32 i;
            s32 yy = y + row;
            s32 y1 = y + row + 1;

            for (i = 0; i < w - mw; i += mw) {
                sprite_draw_clipped(self->mid, ox + i, yy + 1, 6, ((s32)self->alpha << 24) | 0x808080, ox + i, y + row, ox + i + mw, y + row + mh, 0, 0);
            }
            for (; i < w; i++) {
                sprite_draw_clipped(self->mid, ox + i, y1, 6, ((s32)self->alpha << 24) | 0x808080, ox + i, y + row, ox + i + 1, y + row + mh, 0, 0);
            }
        }
    }
}
