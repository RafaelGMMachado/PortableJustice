// A camada de controle do port, no lugar de FUN_0031ca48 (leitura) e FUN_0031c978 (nome de cada porta). Quem
// monta o quadro preenche os buffers no formato do scePad (32 bytes, ver port/input/pad.hpp).
#pragma once
#include <cstdint>

#include "globals.hpp"

namespace jlh::game {

struct PadData {
    bool present;       // falso: a leitura não devolve nada, como com o controle desligado
    uint8_t bytes[32];  // buffer do scePad, no modo DualShock 2
};

extern PadData g_pad_data[kPads];  // um por controle lógico

}  // namespace jlh::game
