#include "dma.hpp"

#include <algorithm>
#include <cstdio>
#include <smmintrin.h>

#include "console.hpp"
#include "ribbon.hpp"

extern "C" float port_sprite_across();  // em camera.c

namespace jlh::app {

constexpr int kParticles = 20, kRibbon = 38;
constexpr uint32_t kState = 1014;  // o pacote que 68 e 72 mandam entre os dois desenhos

// Os programas que viram malhas.
struct MeshProgram {
    int pc, after;   // onde começa e de onde o MSCNT continuaria
    bool bones;      // cada vértice tem a sua mistura de matrizes; senão, uma para todos
    uint32_t reflection;  // com reflexo, a mesma tira sai duas vezes, com o reflexo e com a textura comum
};
constexpr MeshProgram kMeshPrograms[] = {{66, 802, true, gs::kNoReflection}, {68, 993, true, gs::kSheen}, {70, 1387, false, gs::kNoReflection}, {72, 1669, false, gs::kGlaze}};
const MeshProgram* meshProgram(int pc) {
    for (const MeshProgram& one : kMeshPrograms)
        if (one.pc == pc) return &one;
    return nullptr;
}
namespace {

// Chama `data(bytes, quadwords)` para cada trecho da lista e, com `tags`, `tag(palavras)` para a metade alta de cada etiqueta.
template <class Tag, class Data> void walkChain(uint32_t address, Tag tag, Data data) {
    uint32_t back[2];
    int depth = 0;
    for (int count = 0;; ++count) {
        if (count > 200000) fail("lista de DMA sem fim em %08x", address);
        const uint8_t* at = physical(address);
        uint32_t w[4];
        std::memcpy(w, at, sizeof w);
        const uint32_t quads = w[0] & 0xFFFF, kind = w[0] >> 28 & 7, after = address + 16;
        tag(w + 2);
        const bool outside = kind == 0 || kind == 3 || kind == 4;
        if (quads) data(outside ? physical(w[1]) : physical(after), quads);
        switch (kind) {
        case 0: case 7: return;                       // refe, end
        case 1: address = after + 16 * quads; break;  // cnt
        case 2: address = w[1]; break;                // next
        case 3: case 4: address = after; break;       // ref, refs
        case 5:                                       // call
            if (depth == 2) fail("DMA: terceira chamada aninhada em %08x", address);
            back[depth++] = after + 16 * quads;
            address = w[1];
            break;
        case 6:                                       // ret
            if (!depth) return;
            address = back[--depth];
            break;
        }
    }
}

}  // namespace

void sendGif(GsThread& gs, uint32_t address) {
    walkChain(address, [](const uint32_t*) {}, [&](const uint8_t* data, uint32_t quads) { gs.transfer(2, data, 16 * quads); });
}
void sendGif(GsThread& gs, uint32_t address, uint32_t quads) { gs.transfer(2, physical(address), 16 * quads); }
void sendVif1(Vif1& vif, uint32_t address) {
    walkChain(address, [&](const uint32_t* words) { vif.feed(words, 2); },
              [&](const uint8_t* data, uint32_t quads) { vif.feed(reinterpret_cast<const uint32_t*>(data), 4 * quads); });
    vif.runWaiting();
}

void Vif1::restore(const State& s, const uint8_t* micro, const vu1::Registers& registers) {
    std::memcpy(micro_.data(), micro, micro_.size() * 8);
    program_.load(micro_);
    registers_ = registers;
    vif_.cl = s.cycle & 0xFF, vif_.wl = s.cycle >> 8 & 0xFF, vif_.mode = s.mode & 3, vif_.mask = s.mask;
    std::memcpy(vif_.row, s.row, sizeof vif_.row), std::memcpy(vif_.col, s.col, sizeof vif_.col);
    base_ = s.base, ofst_ = s.ofst, tops_ = s.tops, itops_ = s.itops, second_ = s.stat >> 7 & 1;
}

void Vif1::feed(const uint32_t* words, size_t count) {
    while (count) {
        if (!left_) {
            begin(*words++), --count;
            continue;
        }
        if (payload_.empty() && count >= left_) {  // inteiro na lista: usa de lá
            data_ = words, size_ = left_;
            words += size_, count -= size_, left_ = 0;
            finish();
            continue;
        }
        const size_t take = count < left_ ? count : left_;
        payload_.insert(payload_.end(), words, words + take);
        words += take, count -= take, left_ -= take;
        if (!left_) data_ = payload_.data(), size_ = payload_.size(), finish();
    }
}

void Vif1::begin(uint32_t code) {
    code_ = code;
    payload_.clear();
    data_ = nullptr, size_ = 0;
    const uint32_t command = code >> 24 & 0x7F, number = code >> 16 & 0xFF, value = code & 0xFFFF;
    if (command >= 0x60) {
        const uint32_t part = (32u >> (command & 3)) * ((command >> 2 & 3) + 1), amount = number ? number : 256;
        const uint32_t read = vif_.wl <= vif_.cl ? amount : vif_.cl * (amount / vif_.wl) + (amount % vif_.wl < vif_.cl ? amount % vif_.wl : vif_.cl);
        left_ = (part * read + 31) / 32;
        if (!left_) finish();
        return;
    }
    switch (command) {
    case 0x00: case 0x06: case 0x07: break;              // NOP, MSKPATH3, MARK
    case 0x10: case 0x11: case 0x13: runWaiting(); break;  // as esperas pela VU1
    case 0x01: vif_.cl = value & 0xFF, vif_.wl = value >> 8; break;
    case 0x02: ofst_ = value & 0x3FF, second_ = false, tops_ = base_; break;
    case 0x03: base_ = value & 0x3FF; break;
    case 0x04: itops_ = value & 0x3FF; break;
    case 0x05: vif_.mode = value & 3; break;
    case 0x14: case 0x15: start(value); break;  // MSCAL, MSCALF
    case 0x17: start(-1); break;                // MSCNT
    case 0x20: left_ = 1; break;              // STMASK
    case 0x30: case 0x31: left_ = 4; break;   // STROW, STCOL
    case 0x4A: runWaiting(); left_ = 2 * (number ? number : 256); break;                // MPG
    case 0x50: case 0x51: runWaiting(); left_ = 4 * (value ? value : 65536); break;     // DIRECT, DIRECTHL
    default: fail("VIF1: comando %08x desconhecido", code);
    }
}

void Vif1::finish() {
    const uint32_t command = code_ >> 24 & 0x7F, value = code_ & 0xFFFF;
    if (command >= 0x60) return unpack();
    if (command == 0x20) vif_.mask = data_[0];
    if (command == 0x30) std::memcpy(vif_.row, data_, 16);
    if (command == 0x31) std::memcpy(vif_.col, data_, 16);
    if (command == 0x4A) {
        if (value + size_ / 2 > micro_.size()) fail("VIF1: microprograma passa do fim");
        std::memcpy(micro_.data() + value, data_, 4 * size_);
        program_.load(micro_);
    }
    if (command >= 0x50) {
        ++stats.packets;
        gs_.transfer(1, reinterpret_cast<const uint8_t*>(data_), 4 * size_);
    }
}

void Vif1::unpack() {
    const uint8_t* const from = reinterpret_cast<const uint8_t*>(data_);
    vifUnpack(vif_, code_, (code_ & 0x3FF) + (code_ >> 15 & 1 ? tops_ : 0), from, from + 4 * size_, reinterpret_cast<uint32_t*>(kVu1Data));
}

// No console a VIF segue lendo a lista enquanto a VU1 trabalha, e o jogo conta com isso: manda as coordenadas de textura de um pacote depois
// de iniciar o programa que o transforma. Por isso o programa só roda no próximo ponto em que a VIF esperaria por ele.
void Vif1::start(int pc) {
    runWaiting();
    registers_.top = tops_, registers_.itop = itops_;
    second_ = !second_;
    tops_ = second_ ? base_ + ofst_ : base_;
    waiting_ = true, waitingPc_ = pc;
}

void Vif1::runWaiting() {
    if (!waiting_) return;
    waiting_ = false;
    const int pc = waitingPc_ < 0 ? next_ : waitingPc_;
    ribbon_ = pc == kRibbon && port_sprite_across() != 1;
    const MeshProgram* const known = meshProgram(pc);
    const bool drawable = known && mesh(pc);
    if (drawable && !VuProgram::checking) {
        ++stats.programs;
        for (int i = 0; i < passCount_; ++i) {
            if (i) ++stats.packets, sendQuads(kState, packetLength(reinterpret_cast<const uint8_t*>(kVu1Data), kState));
            run_.prim = passes_[i].prim, run_.reflection = passes_[i].reflection;
            ++stats.packets, ++stats.meshes;
            gs_.mesh({run_, matrices_.data(), matrices_.size(), vertices_.data(), vertices_.size()});
        }
        next_ = known->after;
        return;
    }
    checked_ = drawable ? 0 : -1;
    next_ = program_.run(registers_, reinterpret_cast<uint8_t*>(kVu1Data), pc, [](void* self, int address) { static_cast<Vif1*>(self)->kick(address); }, this);
    ++stats.programs;
    // O começo do programa das partículas deixa em VF9 a largura e a altura delas em pixels do GS (2 e 1, de 4:3); ver camera.c.
    if (pc == kParticles && port_sprite_across() != 1) {
        const float across = 2 * port_sprite_across();
        std::memcpy(&registers_.vf[9][0], &across, 4);
    }
}

// As matrizes dos vértices de um personagem, como os programas 66 e 68 as montam: cada item da lista em `entry` diz os ossos (x e z) e os pesos (y e w).
// Um osso só vale para os `w` vértices seguintes; dois a quatro, para um. `after`: o que vem depois da lista.
bool Vif1::bones(uint32_t entry, uint32_t count, uint32_t& after) {
    const uint32_t* const memory = reinterpret_cast<const uint32_t*>(kVu1Data);
    const auto quad = [memory](uint32_t index) { return memory + 4 * (index & 0x3FF); };
    const auto column = [&](uint32_t bone, int i) { return _mm_load_ps(reinterpret_cast<const float*>(quad((bone & 0xFFFF) + i))); };
    const vu::V one = _mm_set1_ps(1), scale = vu::constant(quad(1023)[1]);
    const auto weight = [&](uint32_t value) { return vu::mul<15>(_mm_set1_ps(static_cast<float>(static_cast<int32_t>(value))), scale); };
    constexpr uint32_t kNone = 255;
    matrices_.clear();
    uint32_t until = 0;
    for (uint32_t i = 0; i < count + 2; ++i) {  // o programa dá duas voltas a mais, e elas também andam na lista
        if (i == until) {
            const uint32_t* const first = quad(entry++);
            gs::MeshMatrix& matrix = matrices_.emplace_back();
            if ((first[2] & 0xFFFF) == kNone) {
                for (int c = 0; c < 4; ++c) _mm_storeu_ps(matrix.column[c], column(first[0], c));
                until = i + (first[3] & 0xFFFF);
            } else {
                vu::V mixed[4];
                for (int c = 0; c < 4; ++c) mixed[c] = vu::madd<15>(vu::mul<15>(column(first[2], c), weight(first[3])), column(first[0], c), weight(first[1]));
                if (static_cast<int32_t>(first[1]) + static_cast<int32_t>(first[3]) != 255) {
                    const uint32_t* const second = quad(entry++);
                    for (int c = 0; c < 4; ++c) mixed[c] = vu::madd<15>(vu::mul<15>(column(second[0], c), weight(second[1])), mixed[c], one);
                    if ((second[2] & 0xFFFF) != kNone)
                        for (int c = 0; c < 4; ++c) mixed[c] = vu::madd<15>(vu::mul<15>(column(second[2], c), weight(second[3])), mixed[c], one);
                }
                for (int c = 0; c < 4; ++c) _mm_storeu_ps(matrix.column[c], mixed[c]);
                until = i + 1;
            }
        }
        if (i < count) bone_[i] = static_cast<uint32_t>(matrices_.size() - 1);
    }
    after = entry;
    return !matrices_.empty();
}

// Os programas 66 e 68 (personagens) e 70 e 72 (cenário) viram uma malha que a placa de vídeo transforma e ilumina: lê a memória da VU1 como eles e deixa
// em `run_`, `matrices_`, `vertices_` e `passes_` o que mandariam desenhar. Não refaz os registradores e a saída deles, que nenhum programa lê depois.
// False: não é o caso comum, o programa roda.
bool Vif1::mesh(int pc) {
    const MeshProgram& program = *meshProgram(pc);
    if (!program_.loaded(vu::kVu1)) return false;
    const uint32_t* const memory = reinterpret_cast<const uint32_t*>(kVu1Data);
    const auto quad = [memory](uint32_t index) { return memory + 4 * (index & 0x3FF); };
    // [1019].w: outra versão do programa dos personagens. [1023].w: a cor mais clara.
    if (program.bones && ((quad(1019)[3] & 0xFFFF) || quad(1023)[3] != 0x4B0000FF)) return false;
    const vu::Rounding rounding;
    const uint32_t top = registers_.top, count = registers_.itop, out = top == 635 ? 385 : 764;
    // Depois das posições e das normais, os lugares (no pacote) de cada vértice, dois adiante; os ossos; as cópias; a etiqueta do pacote, ou as duas.
    if (!count || count > 128) return false;
    const uint32_t places = top + 2 * count;
    uint32_t copies = places + count + 2;
    if (program.bones && !bones(copies, count, copies)) return false;
    const uint32_t more = *quad(copies) & 0xFFFF;
    if (more > 128) return false;
    const uint32_t* const tag = quad(copies + 1 + more);
    const uint32_t loops = tag[0] & 0x7FFF;
    // No pacote, três quadwords por vértice; com reflexo, quatro: a textura comum, a do reflexo, a cor e o lugar. Cada etiqueta pula uma das texturas.
    const uint32_t stride = program.reflection ? 4 : 3;
    passCount_ = program.reflection ? 2 : 1, packet_ = static_cast<int>(out - 1);
    for (int i = 0; i < passCount_; ++i) {
        const uint32_t* const one = quad(copies + 1 + more + (passCount_ - 1 - i));  // a segunda etiqueta sai antes
        if ((one[0] & 0xFFFF) != (loops | 0x8000) || (one[1] & 0xFC004000) != (stride << 28 | 0x4000) || !loops || loops > 128) return false;
        if (stride == 3 ? one[2] != 0x413 : one[2] != 0x413F && one[2] != 0x41F3) return false;
        passes_[i] = {one[1] >> 15 & 0x7FF, one[2] == 0x413F ? program.reflection : gs::kNoReflection};
    }
    if (passCount_ > 1 && !packetLength(reinterpret_cast<const uint8_t*>(kVu1Data), kState)) return false;

    // Que vértice está em cada lugar, e o bit 15 que o programa deixa nele. Os lugares andam de `stride` em `stride`; com quatro, começam na textura do reflexo.
    struct Slot {
        int16_t vertex = -1;
        bool stops = false;
    } slots[128];
    const auto slot = [&](uint32_t place) -> Slot* { 
        const uint32_t from = (place & 0x7FFF) - (stride - 3);
        return from % stride || from >= stride * 128 ? nullptr : &slots[from / stride];
    };
    const auto copy = [&](uint32_t from, uint32_t to) {
        const Slot *const source = slot(from);
        Slot* const target = slot(to);
        if (!target) return false;
        target->vertex = source ? source->vertex : -1, target->stops = to >> 15 & 1;  // sem origem: o lugar é gravado de novo adiante, ou a malha não serve
        return true;
    };
    for (uint32_t i = 0; i < count + 2; ++i) {
        const uint32_t* const place = quad(places + i);
        if (!copy(place[1], place[2])) return false;
        Slot* const own = slot(place[0]);
        if (!own) return false;
        own->vertex = static_cast<int16_t>(static_cast<int>(i) - 2), own->stops = place[0] >> 15 & 1;
        if (i < 2) own->vertex = -1;
    }
    for (uint32_t i = 0; i < more; ++i) {
        const uint32_t* const place = quad(copies + 1 + i);
        const Slot* const first = slot(place[2]);
        const Slot* const second = slot(place[0]);
        if (!first || !second) return false;
        const Slot a = *first, b = *second;
        Slot *const toA = slot(place[3]), *const toB = slot(place[1]);
        if (!toA || !toB) return false;
        *toA = {a.vertex, (place[3] >> 15 & 1) != 0}, *toB = {b.vertex, (place[1] >> 15 & 1) != 0};
    }

    vertices_.resize(loops);
    __m128i wide = _mm_setzero_si128();
    for (uint32_t i = 0; i < loops; ++i) {
        const Slot& from = slots[i];
        if (from.vertex < 0) return false;
        const uint32_t *const place = quad(top + from.vertex), *const normal = quad(top + count + from.vertex), *const texel = quad(out + stride * i);
        const __m128i p = _mm_load_si128(reinterpret_cast<const __m128i*>(place)), n = _mm_load_si128(reinterpret_cast<const __m128i*>(normal));
        __m128i both = _mm_packs_epi32(p, n);
        wide = _mm_or_si128(wide, _mm_or_si128(_mm_xor_si128(_mm_cvtepi16_epi32(both), p), _mm_xor_si128(_mm_cvtepi16_epi32(_mm_srli_si128(both, 8)), n)));
        both = _mm_insert_epi16(_mm_insert_epi16(both, texel[0] & 0x3FFF, 3), texel[1] & 0x3FFF, 7);
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&vertices_[i]), both);
        vertices_[i].run = from.stops ? gs::kNoTriangle : 0, vertices_[i].matrix = program.bones ? bone_[from.vertex] : 0;
    }
    alignas(16) uint32_t beyond[4];  // x, y ou z que não cabe em 16 bits
    _mm_store_si128(reinterpret_cast<__m128i*>(beyond), wide);
    if (beyond[0] | beyond[1] | beyond[2]) return false;

    const auto vf = [this](int i) { return _mm_loadu_ps(reinterpret_cast<const float*>(registers_.vf[i])); };
    run_ = {};
    std::memcpy(run_.lampX, registers_.vf[6], 48);
    std::memcpy(run_.lampColor, registers_.vf[9], 64);
    if (program.bones) {
        run_.light = gs::kSuns;
        std::memcpy(run_.ambient, registers_.vf[5], 16);
        run_.guarded = (quad(1022)[3] & 0xFFFF) != 0;
        _mm_storeu_ps(run_.reflect[0], vu::mul<3>(_mm_load_ps(reinterpret_cast<const float*>(quad(1022))), _mm_setr_ps(64, 64, 0, 0)));
        return true;
    }
    matrices_.resize(1);
    std::memcpy(matrices_[0].column, registers_.vf[1], 64);
    std::memcpy(run_.leastLight, program.reflection ? quad(1015) : registers_.vf[18], 16);
    std::memcpy(run_.reach, registers_.vf[5], 16);
    std::memcpy(run_.falloff, registers_.vf[15], 16);
    std::memcpy(run_.ambient, quad(1020), 16);
    run_.facing = registers_.vi[13] & 0xF0;
    run_.light = (vu::flags<15>(vu::add<15>(vf(5), vf(5))) & 15) == 15 ? gs::kDark : gs::kLamps;
    run_.guarded = (registers_.vi[11] & 0xFFFF) != 0;
    if (program.reflection) {
        std::memcpy(run_.reflect[0], registers_.vf[14], 16), std::memcpy(run_.reflect[1], registers_.vf[17], 16);
        run_.unfloored = 1;
        return true;
    }
    const vu::V least = vu::add<8>(vu::add<8>(vu::add<8>(vu::add<8>(vf(9), vf(10)), vf(11)), vf(12)), _mm_loadu_ps(run_.ambient));
    run_.mayBeNegative = vu::field<3>(vu::sub<8>(least, vu::constant(0x4B000000))) >> 31;
    return true;
}

// XGKICK: o pacote vai para o GS na hora.
void Vif1::kick(int address) {
    const uint8_t* const memory = reinterpret_cast<const uint8_t*>(kVu1Data);
    const int length = packetLength(memory, address), first = std::min(length, vu1::kDataQwords - address);
    if (!length) fail("VU1: pacote sem fim no endereço %d (programa %llu, TOP %d ITOP %d)", address, stats.programs, registers_.top, registers_.itop);
    ++stats.packets;
    if (checked_ >= 0 && address == packet_) {  // --check-vu: a conta da placa, feita aqui, contra o pacote do programa
        if (checked_ >= passCount_) fail("malha: o programa %d a desenhou mais vezes", waitingPc_);
        run_.prim = passes_[checked_].prim, run_.reflection = passes_[checked_].reflection, ++checked_;
        const std::vector<uint8_t> packet = gs::meshPacket({run_, matrices_.data(), matrices_.size(), vertices_.data(), vertices_.size()});
        const uint32_t* const ours = reinterpret_cast<const uint32_t*>(packet.data());
        const int loops = static_cast<int>(vertices_.size()), stride = (length - 1) / loops;
        const auto word = [&](int i) { return reinterpret_cast<const uint32_t*>(memory)[(4 * address + i) & 0xFFF]; };
        if (stride != (passCount_ > 1 ? 4 : 3) || length != 1 + stride * loops) fail("malha: %d vértices em %d quadwords", loops, length);
        for (int i = 0; i < 12 * loops; ++i) {
            static constexpr uint32_t kUsed[12] = {0x3FFF, 0x3FFF, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFFFF, 0xFFFF, 0xFFFFFF0, 0x8000};
            const int part = i / 4 % 3, quad = 1 + i / 12 * stride + (stride == 3 || (!part && !run_.reflection) ? part : part + 1);
            const uint32_t theirs = word(4 * quad + i % 4);
            if ((ours[4 + i] ^ theirs) & kUsed[i % 12]) fail("malha %llu (programa %d): palavra %d é %08x, o programa dá %08x", stats.meshes, waitingPc_, i, ours[4 + i], theirs);
        }
        ++stats.meshes;
    }
    if (ribbon_) {
        // Numa cópia: o programa ainda lê o fim deste pacote para começar o próximo.
        std::vector<uint8_t> copy(16 * length);
        std::memcpy(copy.data(), memory + 16 * address, 16 * first), std::memcpy(copy.data() + 16 * first, memory, 16 * (length - first));
        widenRibbon(copy.data(), length, port_sprite_across());
        gs_.transfer(0, copy.data(), static_cast<int>(copy.size()));
        return;
    }
    sendQuads(address, length);
}

void Vif1::sendQuads(int address, int length) {
    const uint8_t* const memory = reinterpret_cast<const uint8_t*>(kVu1Data);
    const int first = std::min(length, vu1::kDataQwords - address);
    gs_.transfer(0, memory + 16 * address, 16 * first);
    if (length > first) gs_.transfer(0, memory, 16 * (length - first));
}

}  // namespace jlh::app
