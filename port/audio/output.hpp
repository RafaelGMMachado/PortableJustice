// A saída de som do Windows (WASAPI, compartilhada): pede as amostras em blocos curtos, numa thread própria.
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>

namespace jlh::audio {

// `render` preenche N quadros estéreo de 16 bits a 48 kHz. Sem placa de som, continua sendo chamado no mesmo ritmo e o resultado é descartado.
void startOutput(std::function<void(size_t, int16_t*)> render);

}  // namespace jlh::audio
