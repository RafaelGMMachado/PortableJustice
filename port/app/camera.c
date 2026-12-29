// Imagem mais larga que 4:3 durante o jogo: a câmera (FUN_001bbe20) mostra mais dos lados, na mesma altura, e a HUD vai para as bordas novas.
// O GS estreita a HUD em torno do centro (Gs::narrowHud), para ela continuar com a proporção original.
#include "../../decomp/include/function_names.h"
#define FUN_00141fc8 port_screen
#define FUN_00142038 port_clip
#define FUN_001420d0 port_guard
#define FUN_001b8028 port_planes
#define FUN_001bbe20 port_camera
#include "../../decomp/src/FUN_001bbe20.c"
#undef FUN_00141fc8
#undef FUN_00142038
#undef FUN_001420d0
#undef FUN_001b8028
#undef FUN_001bbe20

extern float sqrtf(float);
extern V3 D_006BEFC0[6], D_006BF068[6];  // normais dos planos de recorte; 0 e 1 são os lados
extern void frustum_build(Mat43 *view);

f32 port_across = 1.0f;     // largura do que cabia em 4:3, em relação à imagem de agora: 0,75 em 16:9
s32 port_camera_used = 0;   // a última câmera foi a do jogo, que para de rodar na pausa e na derrota; menus e vídeos continuam em 4:3
s32 port_select_open = 0;   // a tela da escolha de personagem está aberta (character_select.c); a câmera de outra cena a fecha
static f32 across = 1.0f;
static f32 last = 1.0f;       // da última câmera, que as partículas usam

#define NARROWED(port, original) \
    extern void original(Mat44 *m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g); \
    void port(Mat44 *m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g) { original(m, a * across, b, c, d, e, f, g); }
NARROWED(port_screen, matrix_projection)
NARROWED(port_clip, FUN_00142038)
NARROWED(port_guard, FUN_001420d0)

static void widen(V3 *side)
{
    f32 length;
    side->x *= across;
    length = sqrtf(side->x * side->x + side->y * side->y + side->z * side->z);
    side->x /= length, side->y /= length, side->z /= length;
}

void port_planes(Mat43 *view)
{
    const V3 kept[4] = {D_006BEFC0[0], D_006BEFC0[1], D_006BF068[0], D_006BF068[1]};
    if (across != 1.0f) widen(&D_006BEFC0[0]), widen(&D_006BEFC0[1]), widen(&D_006BF068[0]), widen(&D_006BF068[1]);
    frustum_build(view);
    D_006BEFC0[0] = kept[0], D_006BEFC0[1] = kept[1], D_006BF068[0] = kept[2], D_006BF068[1] = kept[3];
}

// As outras cenas (menus).
void world_set_view(V3 *position, Mat43 *rotation)
{
    last = across;
    port_camera_used = 0;
    port_select_open = 0;
    port_camera(position, rotation);
}

// Chamada por FUN_00109f40, em game_camera.c.
void port_game_camera(V3 *position, Mat43 *rotation)
{
    across = port_across;
    world_set_view(position, rotation);
    across = 1.0f;
    port_camera_used = 1;
    port_select_open = 0;
}

// A projeção que as partículas montam por conta própria (FUN_00190418, em particles.c).
// Um brilho virado para a tela: a largura dele nas contas do jogo já vem em pixels do GS, com a proporção de 4:3.
s32 port_sprite(s32 x) { return last == 1.0f ? x : (s32)(x * last); }
f32 port_sprite_across(void) { return last; }

// Um ponto da cena para um texto da HUD: a projeção já é a larga, e o GS ainda vai estreitar o texto.
extern f32 matrix_transform_point_w(V3 *out, Mat44 *m, V3 *v);
f32 port_label(V3 *out, Mat44 *m, V3 *v)
{
    const f32 w = matrix_transform_point_w(out, m, v);
    if (last != 1.0f) out->x /= last;
    return w;
}

void port_particles(Mat44 *m, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g) { matrix_projection(m, a * last, b, c, d, e, f, g); }

// Margens esquerda e direita da HUD, em pixels de 640.
extern s32 port_left(void), port_right(void);
static s32 outward(s32 x) { return port_across == 1.0f ? x : 320 + (s32)((x - 320) / port_across + (x < 320 ? -0.5f : 0.5f)); }
s32 screen_safe_left(void) { return outward(port_left()); }
s32 screen_safe_right(void) { return outward(port_right()); }
