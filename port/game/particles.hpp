// O estado das partículas nos casos de teste. No jogo, os emissores vêm da carga da fase.
#pragma once
#include <cstdint>

namespace jlh::game {

// `objects`: os objetos do mapa, de `size` bytes cada um. O primeiro campo dos emissores passa a apontar para os dados.
void read_particles(uint8_t* objects, int32_t count, int32_t size);
void print_particles();
// Devolve ao primeiro campo dos emissores, numa cópia dos objetos, o valor que ele tinha no original.
void restore_emitter_fields(uint8_t* objects, int32_t size);

}  // namespace jlh::game
