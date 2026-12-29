// O que a tarefa "gameDrawAutoMap" (FUN_00160408) lê nos casos de teste, e o estado que ela deixa.
#pragma once
#include <cstdint>

namespace jlh::game {

// Depois do desenho das partículas (as texturas e os programas da VU1 estão nos mesmos pacotes) e das poses.
void read_automap();
void print_automap();
void* next_sound();  // um som do caso (só o grupo importa), que print_automap sabe reconhecer

}  // namespace jlh::game
