// Os caminhos dos personagens: a tarefa "pathFinding" (FUN_001960e8).
#include "../../decomp/include/function_names.h"
#pragma once
#include <cstdint>

extern "C" void task_pathFinding();
extern "C" void task_plotroute();  // "plotroute": a fila de rotas que o jogo nunca enche

namespace jlh::game {

void read_paths_state();  // no quadro do jogo: só se o sistema existe
void print_paths_state();
int32_t run_doubles();  // comando "doubles": as três contas em double que a busca usa
int32_t run_paths();  // comando "caminhos" do game_tool: pedidos sobre uma grade dada

}  // namespace jlh::game
