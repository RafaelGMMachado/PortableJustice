// O que a tarefa "camera" precisa fora dos objetos: a estrutura dela, os blocos de globais de um caso e os caminhos
// da fase. Usado por camera_tool e game_tool. Provisório: os caminhos vêm do caso (a carga da fase não foi portada), e
// a câmera livre de depuração, o texto de um modo, o escurecimento e o motor do controle só registram a chamada.
#pragma once
#include <cstddef>
#include <cstdint>

namespace jlh::game {

constexpr int kCameraSize = 0xD50, kCameraActor = 0x114;
extern uint8_t g_camera[kCameraSize];

// Nos casos, um ponteiro para ator vai como o número dele mais 1 (0 = nulo); cada ferramenta converte os seus.
void convert_actors(void (*convert)(void*));
void read_camera();        // os blocos e a estrutura; aponta D_003FABF8 para ela
void read_paths();         // D_00575530
void print_camera();       // os mesmos blocos e a estrutura
void print_block_sizes();

}  // namespace jlh::game
