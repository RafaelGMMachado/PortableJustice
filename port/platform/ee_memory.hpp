// Arena de memória do EE: 32 MB de RAM + 16 KB de scratchpad, com tradução de endereço PS2 -> ponteiro
// do host e checagem de limites. Modelo "base + deslocamento" (decisão em port/platform/README.md).
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace jlh::platform {

constexpr uint32_t kEeRamSize = 32u << 20;
constexpr uint32_t kScratchpadBase = 0x70000000u;
constexpr uint32_t kScratchpadSize = 16u << 10;
constexpr uint32_t kInvalidAddress = 0xFFFFFFFFu;

// Segmento do endereço virtual de 32 bits (o mapeamento do kernel do PS2 é a identidade nos 32 MB).
enum class Segment : uint8_t {
    Invalid,        // fora de qualquer região que a arena cobre (registradores de hardware, ROM, TLB...)
    Kuseg,          // 0x00000000..0x01FFFFFF  RAM, em cache
    Uncached,       // 0x20000000..0x21FFFFFF  RAM, sem cache
    UncachedAccel,  // 0x30000000..0x31FFFFFF  RAM, sem cache, escrita acelerada
    Scratchpad,     // 0x70000000..0x70003FFF
    Kseg0,          // 0x80000000..0x81FFFFFF  RAM, em cache (físico = va & 0x1FFFFFFF)
    Kseg1,          // 0xA0000000..0xA1FFFFFF  RAM, sem cache
};

struct Translation {
    Segment segment = Segment::Invalid;
    bool scratchpad = false;  // false: RAM principal
    uint32_t offset = 0;      // deslocamento dentro da RAM ou do scratchpad
};

// Classifica um endereço (sem checar o tamanho do acesso).
Translation classify(uint32_t va);
const char* segment_name(Segment segment);

class EeMemory {
public:
    EeMemory();

    // Ponteiro do host para [va, va+len), ou nullptr se len == 0, se o endereço não for da arena ou se
    // o acesso ultrapassar o fim da região (RAM e scratchpad nunca são contíguos entre si).
    uint8_t* ptr(uint32_t va, uint32_t len);
    const uint8_t* ptr(uint32_t va, uint32_t len) const;

    bool read(uint32_t va, void* dst, uint32_t len) const;
    bool write(uint32_t va, const void* src, uint32_t len);
    bool fill(uint32_t va, uint8_t value, uint32_t len);

    // Acesso tipado: o R5900 exige alinhamento natural (acesso desalinhado = exceção), então recusamos.
    template <class T>
    bool load(uint32_t va, T& out) const {
        if (va % sizeof(T) != 0) return false;
        return read(va, &out, sizeof(T));
    }
    template <class T>
    bool store(uint32_t va, const T& value) {
        if (va % sizeof(T) != 0) return false;
        return write(va, &value, sizeof(T));
    }

    // Ponteiro do host -> endereço PS2 canônico (Kuseg para RAM, 0x7000xxxx para scratchpad), ou
    // kInvalidAddress se o ponteiro não estiver dentro da arena.
    uint32_t to_ps2(const void* host) const;

    // Lê uma string C de até max bytes (inclui o NUL); false se sair da arena ou não houver NUL.
    bool read_cstring(uint32_t va, uint32_t max, std::vector<char>& out) const;

    // 64 bits FNV-1a de [va, va+len): usado para comparar estados em testes, sem copiar a memória.
    uint64_t hash(uint32_t va, uint32_t len) const;

    uint8_t* ram_base() { return ram_.data(); }
    uint8_t* scratchpad_base() { return spr_.data(); }

private:
    std::vector<uint8_t> ram_;
    std::vector<uint8_t> spr_;
};

}  // namespace jlh::platform
