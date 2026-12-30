// O que o programa do port enxerga da memória do jogo: os dados estão nos endereços do console (ver tools/game_image/build.py).
#pragma once

#include <cstdint>
#include <cstring>

namespace jlh::app {

constexpr uint32_t kRam = 0x00100000, kRamEnd = 0x02000000, kTextEnd = 0x0039FFD8, kScratch = 0x70000000, kVu1Data = 0x1100C000;

template <class T> T& at(uint32_t address) { return *reinterpret_cast<T*>(address); }
inline int32_t& word(uint32_t address) { return at<int32_t>(address); }

// Chama uma função do jogo pelo endereço dela.
template <class R = void, class... A> R call(uint32_t address, A... arguments) {
    return reinterpret_cast<R (*)(A...)>(address)(arguments...);
}

// Endereço de DMA -> ponteiro: sem os espelhos da memória, e com o bit 31 (ou 0x70000000) no scratchpad.
// Memória a mais, que o console não tem; o DMA também a alcança.
constexpr uint32_t kExtra = 0x0C000000, kExtraSize = 24 << 20;
constexpr uint32_t kImages = kExtra + kExtraSize, kImagesSize = 1 << 20;  // as figuras do port (achievements_draw.cpp)
// As cópias dos quadrados distantes do cenário, para a imagem mais larga que 4:3 (world_textures.cpp).
constexpr int kFarCells = 15;  // os quadrados mais próximos em volta da câmera
constexpr uint32_t kFar = kImages + kImagesSize, kFarCellSize = 0x180000;
constexpr uint32_t kBeyond = kExtraSize + kImagesSize + kFarCells * kFarCellSize;  // tudo o que há a partir de kExtra
constexpr bool isExtra(uint32_t address) { return address - kExtra < kBeyond; }
// A reserva: mais memória para o jogo repartir, que só entra na lista dele quando a do console acaba (boot.cpp). Até lá, tudo fica como no PS2.
// Está dentro do programa porque o jogo confere que os endereços não passam de 0x08000000.
constexpr uint32_t kReserveSize = 16 << 20;
alignas(128) inline uint8_t g_reserve[kReserveSize];
inline bool isReserve(uint32_t address) { return address - reinterpret_cast<uint32_t>(g_reserve) < kReserveSize; }
inline uint8_t* physical(uint32_t address) {
    if (isExtra(address) || isReserve(address)) return reinterpret_cast<uint8_t*>(address);
    if (address >= kScratch) return reinterpret_cast<uint8_t*>(kScratch | (address & 0x3FF0));
    return reinterpret_cast<uint8_t*>(address & 0x01FFFFFF);
}

// Fora do código do jogo valem o arredondamento e os denormais normais do PC.
class HostFloat {
public:
    HostFloat();
    ~HostFloat();
    HostFloat(const HostFloat&) = delete;
    HostFloat& operator=(const HostFloat&) = delete;
};
void consoleFloat();  // corta em direção a zero e troca denormais por zero, como o EE

[[noreturn]] void fail(const char* format, ...);

}  // namespace jlh::app
