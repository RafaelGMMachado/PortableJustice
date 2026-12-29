// O recorte dos menus em Flash (as listas que rolam) numa imagem mais larga que 4:3. Ele é um retângulo do GS, nos 640 pontos do console, e não é
// estreitado com o que está dentro (Gs::narrowHud): aqui vai junto. Um lado encostado na borda da tela continua nela. Em 4:3 é o do jogo.
#include "../../decomp/include/function_names.h"
#define FUN_0033f9d0 port_flash_clip
#include "../../decomp/src/FUN_0033f9d0.c"
#undef FUN_0033f9d0

extern f32 port_across;

extern s32 D_003F7F30;  // as posições vão até 796, e não 640: FUN_0019bf70

static f32 narrowed(f32 x)
{
    const f32 width = D_003F7F30 ? 796.0f : 640.0f;
    return x <= 0 || x >= width ? x : width / 2 + (x - width / 2) * port_across;
}

void flash_set_scissor(Packet *p, s32 scissor, Rect *r)
{
    if (scissor && r && port_across != 1.0f) {
        Rect here = {narrowed(r->x0), narrowed(r->x1), r->y0, r->y1};
        port_flash_clip(p, scissor, &here);
    } else
        port_flash_clip(p, scissor, r);
}
