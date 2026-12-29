#pragma once
// O que a tarefa "HUD Draw" (FUN_001694f0) usa além de hud.hpp: fontes, imagens, painéis, textos e poderes.
#include <cstdint>
#include <string>

namespace jlh::game {

void read_hud_draw();
void print_hud_draw();
void partners_to_original();  // Player::busy: o endereço do console, para comparar
void partners_to_native();    // e o objeto falso, para rodar
void print_hud_draw_globals();  // nome, tamanho e tipo de cada global, na ordem em que read_hud_draw as lê
void* game_texts();  // a tabela de textos falsa
std::string hud_image_name(const void* pointer);  // vazio se não é uma imagem da HUD

}  // namespace jlh::game
