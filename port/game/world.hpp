// O que a tarefa de desenho do cenário (FUN_00160430) precisa: a árvore do mapa, os objetos dele, as texturas, o céu
// e o buffer de desenho. No jogo isso vem da carga da fase; aqui, do caso de teste.
#pragma once
#include <cstdint>

namespace jlh::game {

// Buffer onde o C monta os pacotes do GS (D_003FAA64 aponta para o começo).
void start_draw_buffer();
void read_world();
void print_world();
// O que a tarefa do mapa da fase lê do mapa: a textura e um campo que não pode ser zero. Depois de read_world.
void set_map_chart(void* texture, int32_t field);
// D_003F7368 é o ponteiro para o mapa: nos casos vai com o valor do original, e é trocado na hora de imprimir.
void with_original_map(void (*print)());

}  // namespace jlh::game
