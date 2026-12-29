// O minimapa numa imagem mais larga que 4:3. Os marcadores são da HUD, e o GS os estreita (Gs::narrowHud); o mapa vai pela VU1 e o recorte é do GS,
// então os dois são estreitados aqui, em torno do mesmo centro. Em 4:3 a conta é a do jogo.
extern float port_across;
#define MAP_ACROSS (2.0f * port_across)
#define MAP_SIDE(x) (port_across == 1.0f ? (x) : (s32)(640 + ((x) - 640) * port_across + 0.5f))
#include "../../decomp/src/FUN_00177ac8.c"
