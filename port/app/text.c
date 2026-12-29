// O desenho de texto do jogo com outro nome, e a variante com as linhas dos dois campos no modo rápido, para hud.cpp chamar.
#include "../../decomp/include/function_names.h"
#define FUN_0014e6d8 port_text
#include "../../decomp/src/FUN_0014e6d8.c"

extern s32 D_003F73F8;  // alfa dos ícones

typedef struct { short pad0[5], yoff, pad12[2]; } PortGlyph;
extern struct { s32 pad0[2]; PortGlyph *glyphs; s32 padC; struct { short width, height; } *image; } *D_003FAAFC;
extern s32 FUN_0014f820(void);

s32 port_pictures = 0;  // há pacotes de texturas: Gs::pictured precisa saber onde a segunda metade da fonte começa, e a altura dela

// Como set_mode, com a origem (XYOFFSET_1) no lugar. `odd`: uma linha abaixo, e as linhas de cada metade da textura trocam de vez.
static void set_rows(s32 rows, s32 odd)
{
    dma_flush();
    gif_open();
    gif_add(rows, 0x22);
    gif_add((u64t)(0x7200 - (odd << 4)) << 32 | 0x5800, 0x18);
    if (port_pictures) {  // CLAMP_1 no modo 1 limita pela textura, e o resto dele o console não olha
        const s32 height = D_003FAAFC->image->height;
        gif_add((u64t)height << 34 | (u64t)(height >> 1) << 24 | 5, 8);
        ++D_003FAB0C;
    }
    gif_close();
    D_003FAB04 = (u16 *)D_00572860.p;
    D_00572860.p[0] = ((u64t)0x9000 << 46) | 0x8000;
    D_00572860.p[1] = 0x53;
    D_003FAB1C = rows ^ odd;
    D_00572860.p += 2;
    D_003FAB0C += 4;
}

void port_text_both(s32 x, s32 y, const u16 *str, s32 len)
{
    if (D_003F7318 - (s32)((D_003FAA68 - D_003FAA64) >> 3) < 6000)
        return;
    // Numa linha ímpar, FUN_0014e0b0 sobe ou desce o texto uma linha a cada quadro: a TV entrelaçada compensava, a janela não. Ele vai na linha par
    // de cima, com a origem uma linha abaixo.
    const s32 odd = (y - D_003FAAFC->glyphs[33].yoff - FUN_0014f820()) & 1;
    const s32 alpha = D_003F73F8;
    y -= odd;
    D_003F7334 = 1;
    set_rows(2, odd);
    text_draw_glyphs(x, y, str, len);
    set_rows(3, odd);
    D_003F73F8 = alpha;  // um ícone no texto troca o valor, e no segundo passe sairia transparente
    text_draw_glyphs(x, y, str, len);
    set_rows(0, 0);
    D_003F7334 = 0;
}
