// A tela de poderes, boosts, bio e registro, na proporção escolhida. O original aponta a câmera uma vez, ao abrir; aqui ela é refeita quando a
// proporção muda com a tela aberta (ao terminar o carregamento, ou com a janela de outro tamanho). Ver camera.c.
#include "../../decomp/include/function_names.h"
#define FUN_001a6068 port_powers_step
#define FUN_001bbe20 port_powers_camera
#include "../../decomp/src/FUN_001a6068.c"
#undef FUN_001a6068
#undef FUN_001bbe20

extern void port_game_camera(V3 *position, Mat34 *rotation);
extern f32 port_across;

static V3 place;
static Mat34 turn;
static f32 shown;  // a proporção da última câmera desta tela; 0: fechada

void port_powers_camera(V3 *position, Mat34 *rotation)
{
    place = *position, turn = *rotation;
    shown = port_across;
    port_game_camera(position, rotation);
}

s32 two_hero_scene_update(void)
{
    const s32 open = port_powers_step();
    if (!open)
        shown = 0.0f;
    else if (shown != 0.0f && shown != port_across)
        port_powers_camera(&place, &turn);
    return open;
}
