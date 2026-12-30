// Os dados do programa do PS2 montados do programa do Xbox (default.xbe), com a receita de xbox_recipe.hpp. O que ela não traz é completado em xbox_data.cpp.
#include "xbox_data.hpp"

#include <bit>
#include <cstring>
#include <stdexcept>

#include "xbox_recipe.hpp"

namespace jlh::app {
namespace {

// O que o programa do Xbox tem num endereço da memória dele: os trechos estão no começo do arquivo.
class Xbe {
public:
    explicit Xbe(const std::vector<uint8_t>& file) : file_(file) {
        if (file.size() < 0x180 || std::memcmp(file.data(), "XBEH", 4)) throw std::runtime_error("unknown default.xbe");
        base_ = field(0x104), count_ = field(0x11C), first_ = field(0x120) - base_;
    }
    const uint8_t* at(uint32_t address, uint32_t size) const {
        for (uint32_t i = 0; i < count_; ++i) {
            const uint32_t section = first_ + 0x38 * i, start = field(section + 4), from = field(section + 0xC), length = field(section + 0x10);
            if (address >= start && address - start < length && size <= length - (address - start) && size_t{from} + length <= file_.size()) return &file_[from + (address - start)];
        }
        throw std::runtime_error("unknown default.xbe");
    }

private:
    uint32_t field(size_t at) const {
        uint32_t value;
        if (at + 4 > file_.size()) throw std::runtime_error("unknown default.xbe");
        std::memcpy(&value, &file_[at], 4);
        return value;
    }
    const std::vector<uint8_t>& file_;
    uint32_t base_ = 0, count_ = 0, first_ = 0;
};

}  // namespace

XboxProgram readXboxProgram(const std::vector<uint8_t>& file) {
    constexpr uint32_t kStart = 0x00100000;
    const Xbe xbe(file);
    XboxProgram out{std::vector<uint8_t>(recipe::kSize), std::vector<uint8_t>(recipe::kSize)};
    const auto put = [&](uint32_t to, const void* from, uint32_t size) {
        if (to < kStart || size > recipe::kSize || to - kStart > recipe::kSize - size) throw std::runtime_error("wrong recipe");
        std::memcpy(&out.bytes[to - kStart], from, size), std::memset(&out.known[to - kStart], 1, size);
    };
    uint64_t hash = 14695981039346656037ull;  // de outra versão do programa sairiam outros dados, e o jogo erraria muito depois
    for (const auto& [to, from, size] : recipe::kCopies) {
        const uint8_t* const data = xbe.at(from, size);
        for (uint32_t i = 0; i < size; ++i) hash = (hash ^ data[i]) * 1099511628211ull;
        put(to, data, size);
    }
    if (hash != recipe::kCopied) throw std::runtime_error("unknown default.xbe");
    const uint32_t* value = recipe::kPointers;
    for (const auto& [to, step, count] : recipe::kLists)
        for (uint32_t i = 0; i < count; ++i) put(to + step * i, value++, 4);
    for (const auto& [to, text] : recipe::kClasses) put(to, text, static_cast<uint32_t>(std::strlen(text)) + 1);
    static const uint8_t nothing[0x400] = {};
    for (const auto& [to, size] : recipe::kZeros) put(to, nothing, size);

    // O recuo do objeto numa herança dupla: o compilador do Xbox o guarda com o sinal trocado e em 32 bits.
    int32_t back;
    std::memcpy(&back, xbe.at(0x001D4604, 4), 4);
    const int16_t recoil = static_cast<int16_t>(-back);
    for (uint32_t i = 0; i < 16; ++i) put(0x003B6750 + 8 * i, &recoil, 2);

    // Biblioteca C do PS2. Os tipos de letra: 1 maiúscula, 2 minúscula, 4 algarismo, 8 espaço, 16 sinal, 32 controle, 64 hexadecimal, 128 branco. A primeira posição é a do
    // fim de arquivo.
    uint8_t letters[257] = {};
    for (int c = 0; c < 128; ++c) {
        const bool upper = c >= 'A' && c <= 'Z', lower = c >= 'a' && c <= 'z';
        letters[c + 1] = static_cast<uint8_t>(upper || lower ? (upper ? 1 : 2) | ((c | 32) <= 'f' ? 64 : 0) : c >= '0' && c <= '9' ? 4 : c == ' ' ? 8 | 128 : c > ' ' && c < 127 ? 16 : c >= 9 && c <= 13 ? 32 | 8 : 32);
    }
    put(0x003F5A80, letters, sizeof letters);
    uint8_t lengths[256];  // quantos bits cada número ocupa, para a divisão de 64 bits
    for (uint32_t i = 0; i < 256; ++i) lengths[i] = static_cast<uint8_t>(std::bit_width(i));
    for (const uint32_t to : {0x003F6810u, 0x003F6910u, 0x003F6A10u, 0x003F6B10u}) put(to, lengths, sizeof lengths);
    return out;
}

}  // namespace jlh::app
