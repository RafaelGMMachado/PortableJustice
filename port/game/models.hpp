#pragma once
// Objetos do cenário com modelo próprio (flag 0x800, FUN_001b9ac8): leitura do caso, impressão e fronteiras.
#include <cstdint>
#include <string>
#include <vector>

#include "globals.hpp"

namespace jlh::game {

// `objects`: os do mapa, com `size` bytes cada. O campo 0 dos que têm modelo passa a apontar para a definição dele e o
// campo 4, para a animação que ele usa.
void read_models(uint8_t* objects, int32_t count, int32_t size);
// Devolve numa cópia dos objetos o que os dois campos tinham no original; o segundo vai como o número da animação.
void restore_model_fields(uint8_t* objects, int32_t size);
void print_models();
constexpr size_t kResourceSize = 0x800;      // com os 0x100 bytes do nome
void* resource_data(int32_t number);         // o começo de um recurso, no nome
PoseBuffer* pose_buffer(int32_t number);  // os da fila, o temporário e o vazio
// Onde fica a máscara de sombra do chão no mapa: definida em world.cpp.
void set_map_mask(const int32_t (&box)[4], uint8_t* bits);
// Num pacote do GS, troca os endereços dos buffers de pose pelo número deles.
void number_pose_buffers(std::vector<uint8_t>& packet);
// "r" e o número do recurso (modelo, material ou animação) que está no endereço; vazio = nenhum.
std::string resource_name(const void* pointer);

}  // namespace jlh::game
