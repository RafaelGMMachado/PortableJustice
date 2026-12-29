// Comprime uma imagem em BC7, com dois dos oito modos do formato, por bloco de 4 x 4: o 6, uma reta de 16 cores com alfa, que serve a quase tudo numa textura
// ampliada, e o 5, com quatro cores e quatro alfas separados, para onde a transparência não acompanha a cor.
#pragma once

#include <cstdint>

namespace jlh::textures {

void packBlock(const uint8_t rgba[64], uint8_t out[16]);

}  // namespace jlh::textures
