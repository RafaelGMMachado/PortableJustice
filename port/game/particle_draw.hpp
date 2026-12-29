// O que a tarefa "drawParticles" (FUN_0018a9f8) lê nos casos de teste, e o estado que ela deixa.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace jlh::game {

// Depois das partículas, das luzes e dos pacotes carregados.
void read_particle_draw();
void print_particle_draw();
// Uma textura das partículas ou dos brilhos: o endereço que ela tinha no original, 0 = não é uma delas.
uint32_t particle_texture(const void* pointer);
// O contrário: a textura do caso que tinha esse endereço, nulo para 0.
void* particle_texture_from(uint32_t original);
// O pacote "vu.lmp", com os programas da VU1 que desenham os rastros e o chão; nulo para outro nome.
void* particle_lump(const char* name);
// Troca, nas tags de DMA que apontam para fora do pacote, os endereços do PC pelos do original.
void original_particle_addresses(std::vector<uint8_t>& packet);

}  // namespace jlh::game
