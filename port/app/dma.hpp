// As listas de DMA do jogo, percorridas na hora do envio: o canal do GIF (texturas e registradores) e o do VIF1 (geometria).
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

#include "gs_thread.hpp"
#include "vu.hpp"
#include "vif_unpack.hpp"

namespace jlh::app {

// PROVISÓRIO: a VU1 roda os microprogramas do jogo traduzidos para C++ (tools/vu_translate.py) até eles virarem shaders.
class Vif1 {
public:
    explicit Vif1(GsThread& gs) : gs_(gs), micro_(vu1::kMicroInstructions) {}

    struct State {
        uint32_t cycle, mode, mask, itops, base, ofst, tops, itop, top, stat, row[4], col[4];
    };
    void restore(const State& state, const uint8_t* micro, const vu1::Registers& registers);
    void feed(const uint32_t* words, size_t count);
    void runWaiting();  // roda o programa pedido por último, se ainda não rodou
    bool idle() const { return !left_; }

    struct Stats {
        uint64_t programs = 0, packets = 0, meshes = 0;
    } stats;

private:
    void begin(uint32_t code);
    void finish();
    void unpack();
    void start(int pc);
    void kick(int address);
    void sendQuads(int address, int length);
    bool mesh(int pc);
    bool bones(uint32_t entry, uint32_t count, uint32_t& after);

    GsThread& gs_;
    std::vector<vu1::MicroPair> micro_;
    VuProgram program_{{&vu::kVu1, &vu::kFloor, &vu::kMap, &vu::kSwoosh}};
    vu1::Registers registers_;
    int next_ = 0;  // de onde o MSCNT continua
    bool waiting_ = false;
    gs::MeshRun run_;  // o pedaço que mesh() leu
    std::vector<gs::MeshMatrix> matrices_;
    std::vector<gs::MeshVertex> vertices_;
    uint32_t bone_[128] = {};   // a matriz de cada vértice da memória
    struct { uint32_t prim, reflection; } passes_[2] = {};  // cada vez que o programa o desenha
    int passCount_ = 0, packet_ = 0;
    int checked_ = -1;  // com --check-vu, quantos pacotes do pedaço o programa que roda agora já mandou; -1: não é um pedaço
    bool ribbon_ = false;  // roda agora o programa dos rastros
    int waitingPc_ = 0;  // -1: continua de next_
    VifState vif_;
    uint32_t base_ = 0, ofst_ = 0, tops_ = 0, itops_ = 0;
    bool second_ = false;  // DBF
    uint32_t code_ = 0;
    size_t left_ = 0;
    std::vector<uint32_t> payload_;                    // só o que chegou em pedaços
    const uint32_t* data_ = nullptr;  // os dados do comando atual
    size_t size_ = 0;
};

void sendGif(GsThread& gs, uint32_t address);                  // lista
void sendGif(GsThread& gs, uint32_t address, uint32_t quads);  // um trecho só
void sendVif1(Vif1& vif, uint32_t address);

}  // namespace jlh::app
