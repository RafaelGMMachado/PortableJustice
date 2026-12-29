#include "../../decomp/include/function_names.h"
#pragma once
#include <cstdint>
// A tarefa "flashPlayerDraw" (FUN_0032fc70): o desenho dos filmes Flash dos menus e dos personagens por cima deles.

extern "C" void task_flashPlayerDraw();

namespace jlh::game {

void add_flash_regions();  // antes dos blocos do console: as tabelas de métodos e a pilha de contexto
void read_flash_draw();    // depois de tudo: globais, donos das poses e o que os retratos leem dos heróis
void print_flash_draw();
int32_t run_wide_conversions();  // comando "conversoes" do game_tool

}  // namespace jlh::game
