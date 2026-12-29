// Scripts falsos no lugar do interpretador do jogo, que ainda não foi portado.
#pragma once
#include <vector>

#include "case_io.hpp"

namespace jlh::game {

struct Script {
    const VtableEntry* vtable;
    Script();
};
extern Script g_scripts[2];
extern std::vector<int32_t> g_results;  // retornos dos scripts, em ordem; depois do último, -1
extern size_t g_next_result;

void read_script_slots();    // 22 x (espera, script, função, tempo)
void read_script_results();  // quantidade e retornos
void print_script();         // a vaga atual e as 22 vagas, sem quebra de linha

}  // namespace jlh::game
