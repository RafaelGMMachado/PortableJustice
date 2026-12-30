// A escolha de personagem na proporção da imagem. Como a tela de poderes (powers_screen.c), ela aponta a câmera uma vez, ao abrir; aqui a câmera é
// refeita quando a proporção muda com a tela aberta.
#include "../../decomp/include/function_names.h"
#define FUN_001bbe20 port_select_camera
extern int port_heroes;  // 13, ou 15 com o disco de PSP; ver disc.cpp
#define HERO_COUNT port_heroes
#include "../../decomp/src/FUN_0010f098.c"
#undef FUN_001bbe20
#define FUN_00110150 port_select_task
#define FUN_00189e88 port_hero_port  // o controle do personagem: ver HERO em tools/game_image/build.py
#include "../../decomp/src/FUN_00110150.c"
#undef FUN_00110150
#undef FUN_00189e88

typedef V3__FUN_0010f098 Place;
typedef Mtx__FUN_0010f098 Turn;
extern void port_game_camera(Place *position, Turn *rotation);
extern f32 port_across;

static Place place;
static Turn turn;
static f32 shown;  // a proporção da última câmera desta tela; 0: fechada
extern s32 port_select_open;
extern void port_change_costumes(void);  // select_costume.c

void port_select_camera(Place *position, Turn *rotation)
{
    place = *position, turn = *rotation;
    shown = port_across;
    port_game_camera(position, rotation);
}

void task_characterSelectRunTask(void)
{
    port_select_task();
    port_select_open = D_003FA934 != 0;
    if (port_select_open)
        port_change_costumes();
    if (D_003FA934 == 0)
        shown = 0.0f;
    else if (shown != 0.0f && shown != port_across)
        port_select_camera(&place, &turn);
}
