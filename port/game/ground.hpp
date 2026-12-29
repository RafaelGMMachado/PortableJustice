#pragma once
// Altura do terreno (FUN_001b5ec0): a grade de colisão do mapa, lida do caso.
#include <cstdint>

namespace jlh::game {

void read_ground();
void print_ground();
int32_t ground_heights();  // comando "ground" do game_tool: só a altura, em pontos dados
// Põe a grade no mapa: definida em world.cpp. Devolve o mapa.
void* set_map_ground(const int32_t (&box)[4], int16_t** cells, void* items);

}  // namespace jlh::game
