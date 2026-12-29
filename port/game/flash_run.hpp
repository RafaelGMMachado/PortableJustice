#include "../../decomp/include/function_names.h"
#pragma once

// A tarefa "flashPlayerRun" (FUN_0032fb58): as teclas, o avanço dos filmes Flash e o fim da tela que está aberta.
#include <cstdint>

extern "C" {
void task_flashPlayerRun();
// Iniciar, parar e fechar os filmes de uma lista (FUN_0032f710, FUN_0032f6c0 e FUN_0032fb00, o C de decomp/src).
void movie_list_start(int32_t list, int32_t frame, int32_t mode);
void movie_list_stop(int32_t list);
void movie_list_close(int32_t list);
}

namespace jlh::game {

void add_run_globals();
// O estado que só esta tarefa usa, no quadro inteiro.
void read_flash_run();
void print_flash_run();

}  // namespace jlh::game
