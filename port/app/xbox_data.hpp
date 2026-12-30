// Os dados do programa quando o disco é o de Xbox, no lugar dos do SLUS_213.04 (port/README.md).
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace jlh::app {

// O que a receita traz do default.xbe: os dados, a partir de 0x100000, e, para cada byte, se ela o escreveu. Lança std::runtime_error se o programa não é o que ela conhece.
struct XboxProgram { std::vector<uint8_t> bytes, known; };
XboxProgram readXboxProgram(const std::vector<uint8_t>& xbe);
// O mesmo, com o que a receita não cobre completado pelas soluções do port. O que ninguém resolveu fica zero.
std::vector<uint8_t> xboxImage(const std::vector<uint8_t>& xbe);

}  // namespace jlh::app
