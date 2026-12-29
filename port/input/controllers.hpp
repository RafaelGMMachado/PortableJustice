// Todos os controles ligados ao PC: os do XInput e os de PlayStation, lidos direto por HID.
#pragma once

#include <vector>

#include "players.hpp"

namespace jlh::input {

std::vector<Controller> poll_controllers();  // os do XInput primeiro
void controllers_changed();                  // o Windows avisou que um aparelho entrou ou saiu
void vibrate(int id, bool small, uint8_t big);

// playstation_sources.cpp. Os números começam em 100; de 0 a 3 são os do XInput.
void poll_sony(std::vector<Controller>& out);
void find_sony();
void vibrate_sony(int id, bool small, uint8_t big);

}  // namespace jlh::input
