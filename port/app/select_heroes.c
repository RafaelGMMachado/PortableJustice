// Os personagens da tela de escolha, cada um sobre o seu pedestal. Os pedestais são do fundo, que numa imagem larga ocupa a largura toda; o anel e os
// nomes vão junto por Gs::narrowHud. Ver character_select.c.
extern float port_across;
#define HERO_X(x) ((x) + ((x) < 0 ? -1 : 1) * (D_003FA1A8 ? 97.5f : 87.5f) * (1 / port_across - 1))  // a distância do centro, com o que o jogo ainda soma
#include "../../decomp/src/FUN_0010f958.c"
