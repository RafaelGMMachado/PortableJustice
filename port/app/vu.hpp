// Roda os microprogramas da VU: a tradução para C++ quando existe, o interpretador quando não.
#pragma once

#include <algorithm>
#include <cstdint>
#include <memory>
#include <vector>

#include "../graphics/vu_ops.hpp"

namespace jlh::app {

class VuProgram {
public:
    explicit VuProgram(std::vector<const vu::Translated*> known) : known_(std::move(known)) {}

    // O microcódigo mudou: confere se ainda é o que foi traduzido.
    void load(const std::vector<vu1::MicroPair>& micro);
    // Roda a partir de `pc` sobre `memory` (16 KB) e devolve o par seguinte ao último. Cada XGKICK chama `kick`.
    int run(vu1::Registers& registers, uint8_t* memory, int pc, vu::Kick kick, void* context);

    bool loaded(const vu::Translated& one) const { return std::find(loaded_.begin(), loaded_.end(), &one) != loaded_.end(); }

    static bool checking;                  // roda também o interpretador e compara
    static uint64_t compared, interpreted;

private:
    int interpret(vu1::Registers& registers, uint8_t* memory, int pc, std::vector<int>& kicks, std::vector<std::vector<uint8_t>>* packets);

    std::vector<const vu::Translated*> known_, loaded_;  // os que existem e os que estão na micromemória agora
    const std::vector<vu1::MicroPair>* micro_ = nullptr;
    std::unique_ptr<vu1::Program> program_;
};

// Quadwords do pacote GIF que começa em `address`, até o EOP; 0 se ele não termina.
int packetLength(const uint8_t* memory, int address);

}  // namespace jlh::app
