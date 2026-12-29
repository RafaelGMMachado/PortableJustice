// A escolha de personagem: a tarefa "characterSelectRunTask" (FUN_00110150).
#include "../../decomp/include/function_names.h"
#pragma once
#include <cstdint>

extern "C" void task_characterSelectRunTask();

namespace jlh::game {

void read_character_select();
void print_character_select();
int32_t run_character_select();  // comando "escolha" do game_tool: só o giro, com os valores dos controles dados
// O filme Flash aberto agora não tem o mesmo endereço do original: aqui ele volta a ter o do caso.
int32_t movie_number(int32_t movie);

}  // namespace jlh::game
