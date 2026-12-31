// Todos os controles ligados ao PC, pelo SDL3: os de Xbox, os de PlayStation e os outros que ele conhece.
#pragma once

#include <vector>

#include "players.hpp"

namespace jlh::input {

void open_devices();                         // antes de tudo, na thread da janela; sem isso não há controle nenhum
std::vector<Controller> poll_controllers();  // os de PlayStation por último; como estavam na última vez que os eventos foram tratados
void vibrate(int id, bool small, uint8_t big);  // os dois motores: o fino (liga e desliga) e o forte (0..255)

}  // namespace jlh::input
