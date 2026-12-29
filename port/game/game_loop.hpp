// O quadro do jogo: os passos de lógica e, uma vez, as tarefas de desenho.
#pragma once

namespace jlh::game {

// Parte central do laço principal (FUN_001171a8), refeita aqui até ele entrar em C: carga de fase, vídeo,
// troca de buffers e limite de tempo, que ficam em volta deste trecho, ainda não existem no port.
void run_frame();

}  // namespace jlh::game
