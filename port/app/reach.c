// Emblemas e objetos animados só se mexem com um herói a menos de um certo alcance, e em 4:3 o que está além dele está fora da tela. Com a imagem mais
// larga eles ficam à vista de bem mais longe, ainda mais no fundo da cena, então o alcance é o quádruplo (o emblema só é pego no toque).
// tools/game_image/build.py troca a chamada só nesses; armadilhas e inimigos ficam com o alcance do jogo.
#include "../../decomp/include/function_names.h"

extern float port_across;  // camera.c: menor que 1 quando a imagem é mais larga que 4:3
extern int FUN_00181f50(void *self, int reach);

int port_near(void *self, int reach) { return FUN_00181f50(self, port_across < 1.0f ? 4 * reach : reach); }
