#include "vu.hpp"

#include <cstring>

#include "console.hpp"

namespace jlh::app {

bool VuProgram::checking = false;
uint64_t VuProgram::compared = 0, VuProgram::interpreted = 0;

int packetLength(const uint8_t* memory, int address) {
    int total = 0;
    while (total < vu1::kDataQwords) {
        uint64_t tag;
        std::memcpy(&tag, memory + ((address + total) & (vu1::kDataQwords - 1)) * 16, 8);
        const int loops = tag & 0x7FFF, registers = tag >> 60 ? static_cast<int>(tag >> 60) : 16, format = tag >> 58 & 3;
        total += 1 + (format == 0 ? loops * registers : format == 1 ? (loops * registers + 1) / 2 : loops);
        // Um pacote real nunca passa de metade da memória (o buffer é duplo).
        if (tag >> 15 & 1) return total <= vu1::kDataQwords / 2 ? total : 0;
    }
    return 0;
}

void VuProgram::load(const std::vector<vu1::MicroPair>& micro) {
    micro_ = &micro;
    program_.reset();
    const auto there = [&](const vu::Translated* one) { return vu::digestOf(micro.data() + one->first, one->count) == one->digest; };
    original_ = there(resident_);
    loaded_ = {resident_};
    for (const vu::Translated* one : known_)
        if (there(one)) loaded_.push_back(one);
}

int VuProgram::interpret(vu1::Registers& registers, uint8_t* memory, int pc, std::vector<int>& kicks, std::vector<std::vector<uint8_t>>* packets) {
    if (!original_) fail("VU em %d: o interpretador precisa do microprograma original, que só é carregado com --check-vu", pc);
    if (!program_) program_ = std::make_unique<vu1::Program>(micro_->data());
    vu1::Machine machine(*program_, memory, &registers);
    vu1::RunResult result = machine.run(pc);
    if (!result.error.empty()) fail("VU at %d: %s", pc, result.error.c_str());
    std::memcpy(memory, machine.memory(), vu1::kDataBytes);
    std::memcpy(registers.vf, machine.vf(), sizeof registers.vf);
    std::memcpy(registers.vi, machine.vi(), 16 * 4);
    std::memcpy(registers.acc, machine.acc(), sizeof registers.acc);
    registers.vi[16] = machine.status(), registers.vi[17] = machine.mac(), registers.vi[18] = machine.clip();
    registers.vi[20] = machine.r(), registers.vi[21] = machine.i(), registers.vi[22] = machine.q();
    for (vu1::Xgkick& one : result.xgkicks) {
        kicks.push_back(one.address);
        if (packets) packets->push_back(std::move(one.data));
    }
    return (result.pcs.back() + 1) % vu1::kMicroInstructions;
}

int VuProgram::run(vu1::Registers& registers, uint8_t* memory, int pc, vu::Kick kick, void* context) {
    const vu::Rounding rounding;
    const vu::Translated* program = nullptr;
    for (const vu::Translated* one : loaded_)
        if (pc >= one->first && pc < one->first + one->count) program = one;
    if (program && !checking) {
        const int next = program->run(registers, memory, pc, kick, context);
        if (next >= 0) return next;
    }
    std::vector<int> kicks;
    if (!program || !checking) {
        // PROVISÓRIO: o interpretador entrega os pacotes no fim; um pacote refeito no mesmo programa sairia errado.
        ++interpreted;
        const int next = interpret(registers, memory, pc, kicks, nullptr);
        for (const int address : kicks) kick(context, address);
        return next;
    }

    std::vector<uint8_t> copy(vu1::kDataBytes + 16);
    uint8_t* const other = copy.data() + (-reinterpret_cast<intptr_t>(copy.data()) & 15);
    std::memcpy(other, memory, vu1::kDataBytes);
    vu1::Registers expected = registers;
    std::vector<std::vector<uint8_t>> packets;
    const int expectedNext = interpret(expected, other, pc, kicks, &packets);
    struct Watch {
        const uint8_t* memory;
        const std::vector<std::vector<uint8_t>>& packets;
        vu::Kick kick;
        void* context;
        size_t count = 0;
        bool wrong = false;
    } watch{memory, packets, kick, context};
    const int next = program->run(registers, memory, pc, [](void* raw, int address) {
        Watch& w = *static_cast<Watch*>(raw);
        const int length = packetLength(w.memory, address);
        if (w.count >= w.packets.size() || w.packets[w.count].size() != static_cast<size_t>(length) * 16) w.wrong = true;
        else
            for (int i = 0; i < length; ++i)
                if (std::memcmp(&w.packets[w.count][i * 16], w.memory + ((address + i) & 0x3FF) * 16, 16)) w.wrong = true;
        ++w.count;
        w.kick(w.context, address);
    }, &watch);
    const auto check = [&](bool same, const char* what, int where) {
        if (!same) fail("%s at %d (checked program %llu): the translation differs from the interpreter in %s %d", program->name, pc, compared, what, where);
    };
    check(next == expectedNext, "fim", next);
    check(!watch.wrong && watch.count == packets.size(), "packets", static_cast<int>(watch.count));
    for (int i = 4; i < 128; ++i) check(registers.vf[i / 4][i % 4] == expected.vf[i / 4][i % 4], "VF (x4)", i);
    for (int i = 1; i < 16; ++i) check(registers.vi[i] == expected.vi[i], "VI", i);
    check(!std::memcmp(registers.acc, expected.acc, 16), "ACC", 0);
    check(registers.vi[18] == expected.vi[18], "clip", 0);
    check(registers.vi[22] == expected.vi[22], "Q", 0);
    for (int i = 0; i < vu1::kDataBytes / 4; ++i) check(!std::memcmp(memory + 4 * i, other + 4 * i, 4), "memory (word)", i);
    ++compared;
    return next;
}

}  // namespace jlh::app
