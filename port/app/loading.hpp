#pragma once

#include <cstdint>

namespace jlh::app {
bool loadingScreen();  // a tela de carga está aparecendo
void loadedFromDisc(uint32_t bytes);  // a carga andou: de tempos em tempos, a tela de carga ganha um quadro
}
