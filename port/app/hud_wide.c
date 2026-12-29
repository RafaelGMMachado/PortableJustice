// A HUD numa imagem mais larga que 4:3. As margens dela saem dos 640 pontos do console (camera.c) e o GS estreita os vértices em torno do centro
// (Gs::narrowHud). As duas funções do jogo que desenham figuras contam com os 640 pontos:
// - uma descarta a figura que não toca neles;
// - a outra recorta por um retângulo do GS, que fica na tela e por isso não é estreitado: quem corta dos lados é a figura (hud.cpp), e o retângulo só
//   acompanha com folga.
// Em 4:3 as duas são as do jogo.
#include "../../decomp/include/function_names.h"
#include "../../decomp/include/common.h"

extern f32 port_across;
extern s32 port_figure_shift;  // hud.cpp: somado ao x da figura
extern s32 port_cut, port_cut_left, port_cut_right;  // hud.cpp
extern void port_figure(void *img, s32 x, s32 y, s32 ctx, u32 color);
extern void port_piece(void *img, s32 x, s32 y, s32 ctx, u32 color, s32 x0, s32 y0, s32 x1, s32 y1, s8 flipu, s8 flipv);

void sprite_draw(void *img, s32 x, s32 y, s32 ctx, u32 color)
{
    const f32 side = 320 / port_across;
    s32 inside = x;
    if (port_across != 1.0f && x + *(s16 *)img >= 320 - side && x <= 320 + side)
        inside = x < 0 ? 0 : x > 640 ? 640 : x;
    port_figure_shift = x - inside;
    port_figure(img, inside, y, ctx, color);
    port_figure_shift = 0;
}

static s32 on_screen(s32 x, s32 room)
{
    const f32 at = 320 + (x - 320) * port_across + room;
    return port_across == 1.0f ? x : at < 0 ? 0 : (s32)(at + 0.5f);
}

void sprite_draw_clipped(void *img, s32 x, s32 y, s32 ctx, u32 color, s32 x0, s32 y0, s32 x1, s32 y1, s8 flipu, s8 flipv)
{
    port_cut = port_across != 1.0f;
    port_cut_left = x0;
    port_cut_right = x1;
    port_piece(img, x, y, ctx, color, on_screen(x0, -1), y0, on_screen(x1, 1), y1, flipu, flipv);
    port_cut = 0;
}
