// A saída de som (SDL3): pede as amostras em blocos curtos, numa thread própria.
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>

namespace jlh::audio {

// Na thread da janela. `render` preenche N quadros estéreo de 16 bits a 48 kHz. Sem placa de som, continua sendo chamado no mesmo ritmo e o resultado é descartado.
void startOutput(std::function<void(size_t, int16_t*)> render);

}  // namespace jlh::audio
