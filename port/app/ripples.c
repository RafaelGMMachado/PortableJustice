// As ondas de calor, que copiam um pedaço da tela, com a largura da câmera; ver camera.c.
extern int port_sprite(int x);
#define ACROSS(x, n) port_sprite((x) * (n))
// O bit 3, que o GS ignora, diz ao port que na cor de 8 bits estas cópias não perdem nada. Na conta de 16 bits do console cada uma escurece um pouco, e
// em volta do grito da Canário Negro, que tem cem delas, ficava preto.
#define WAVES_DITHER 0x1212303012123038ULL
// Cem cópias também borram o que está atrás. Um ponto da tela recebe só algumas; ondas espalhadas não mudam. Com `--fine 0`, todas, como no console.
extern int port_waves_limit;  // 0: sem limite
extern int port_heat;  // hud.cpp; 0: sem ondas. Esta função só desenha: as partículas andam em outra
static struct { float x, y, size; } shown[128];
static int count;

static int port_wave(float x, float y, float size)
{
    int i, over = 0;

    if (port_waves_limit == 0)
        return 1;
    for (i = 0; i < count; i++) {
        float across = (x - shown[i].x) * 0.5f, down = y - shown[i].y;  // a tela tem dois pontos na largura para um na altura
        float reach = size > shown[i].size ? size : shown[i].size;

        over += across * across + down * down < reach * reach;
    }
    if (over >= port_waves_limit || count == 128)
        return 0;
    shown[count].x = x, shown[count].y = y, shown[count++].size = size;
    return 1;
}

#define WAVE_SHOWN(x, y, size) && port_wave(x, y, size)
#define FUN_0018c4b8 port_waves
#include "../../decomp/src/FUN_0018c4b8.c"
#undef FUN_0018c4b8

void FUN_0018c4b8(void)
{
    count = 0;
    if (port_heat)
        port_waves();
}
