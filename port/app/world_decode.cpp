// As texturas do cenário recortadas: no disco, uma paleta e blocos de 8x8 pixels comprimidos. Aqui viram a lista de envio ao GS, guardada em pedaços
// de 4 KB na memória que o jogo reserva para isso. No console, uma thread faz esse trabalho nas sobras de tempo; aqui é na hora do pedido.
#include "../../decomp/include/function_names.h"
#include <algorithm>
#include <cstring>
#include <utility>
#include <vector>

#include "console.hpp"
#include "world_pieces.hpp"

using namespace jlh::app;

namespace jlh::app {
std::vector<uint8_t> decodeWorldTexture(uint32_t texture);
}

namespace {

constexpr uint32_t kPieceBytes = 0xFF0;  // 4 KB menos a marca de DMA

int32_t& listOf(uint32_t texture) { return word(texture + 0x14); }
int32_t& lastUse(uint32_t texture) { return word(texture + 0x1C); }

// Os códigos têm até 16 bits. Um símbolo é um valor, a repetição de um vizinho ou um dos oito valores mais prováveis depois do anterior.
class BlockDecoder {
public:
    explicit BlockDecoder(const uint8_t* tables) : likely_(tables + 0x400), symbols_(reinterpret_cast<const uint16_t*>(tables + 0xC04)) {
        int32_t count;
        std::memcpy(&count, tables + 0xC00, 4);
        first_ = reinterpret_cast<const uint8_t*>(symbols_ + count);
        last_ = first_ + 0x48;
    }

    void decode(const uint8_t* bits, uint8_t* pixels) const {
        constexpr int kBefore = 17;  // os vizinhos do primeiro valor ficam fora do bloco
        uint8_t values[kBefore + 256] = {};
        uint8_t* const out = values + kBefore;
        uint32_t position = 0;
        uint8_t previous = 0;
        for (int i = 0; i < 256; ++i) {
            uint16_t pair[2];
            std::memcpy(pair, bits + (position >> 4) * 2, 4);
            const uint32_t window = (static_cast<uint32_t>(pair[0]) << 16 | pair[1]) << (position & 15) >> 16;
            int length = 1;
            while (length < 17 && number(last_, length) < static_cast<int32_t>(window >> (16 - length))) ++length;
            if (length == 17) fail("textura do cenário: código inválido");
            position += static_cast<uint32_t>(length);
            const int symbol = symbols_[number(first_, length) + static_cast<int32_t>(window >> (16 - length))];
            previous = symbol < 0x100   ? static_cast<uint8_t>(symbol)
                       : symbol < 0x105 ? out[i + at<int8_t>(0x003F8478 + static_cast<uint32_t>(symbol - 0x100))]
                                        : likely_[previous * 8 + symbol - 0x105];
            out[i] = previous;
        }
        for (int i = 0; i < 256; ++i) pixels[i] = out[at<uint8_t>(0x006B77C0 + static_cast<uint32_t>(i))];
    }

private:
    static int32_t number(const uint8_t* table, int index) {
        int32_t value;
        std::memcpy(&value, table + 4 * index, 4);
        return value;
    }
    const uint8_t* likely_;
    const uint16_t* symbols_;
    const uint8_t *first_, *last_;  // por comprimento: onde começam os símbolos e o maior código
};

void put(std::vector<uint8_t>& to, uint64_t low, uint64_t high) {
    const uint64_t pair[] = {low, high};
    to.insert(to.end(), reinterpret_cast<const uint8_t*>(pair), reinterpret_cast<const uint8_t*>(pair + 2));
}
constexpr uint64_t registers(uint64_t count) { return uint64_t{1} << 60 | 0x8000 | count; }  // seguido de pares valor e registrador
constexpr uint64_t image(uint64_t quads) { return uint64_t{2} << 58 | 0x8000 | quads; }

void release(uint32_t texture) {
    const int32_t list = std::exchange(listOf(texture), 0);
    if (!list) return;
    const Piece* piece = &pieceAt(pieceOf(static_cast<uint32_t>(list)));
    while (piece) {
        const uint32_t next = piece->next;
        const_cast<Piece*>(piece)->texture = 0;
        piece = reinterpret_cast<const Piece*>(next);
    }
}

// Um pedaço usado nos últimos quadros não pode ser tomado.
bool isFree(int index) {
    const uint32_t owner = pieceAt(index).texture;
    return !owner || lastUse(owner) <= word(0x003F7370) - 3;
}

void store(uint32_t texture, const std::vector<uint8_t>& list) {
    const int needed = static_cast<int>((list.size() + kPieceBytes - 1) / kPieceBytes);
    int available = 0;
    for (int i = 0; i < kPieces; ++i) available += isFree(i);
    if (available < needed) return;  // o jogo pede de novo no próximo quadro
    int32_t& next = word(0x003F8460);
    lastUse(texture) = word(0x003F7370);
    int32_t* link = &listOf(texture);
    Piece* before = nullptr;
    int32_t first = 0;
    for (size_t done = 0; done < list.size(); done += kPieceBytes) {
        while (!isFree(next)) next = (next + 1) % kPieces;
        Piece& piece = pieceAt(next);
        if (piece.texture) release(piece.texture);
        piece = {texture, 0};
        if (before) before->next = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&piece));
        before = &piece;
        const uint32_t data = pieceData(next), size = static_cast<uint32_t>(std::min<size_t>(kPieceBytes, list.size() - done));
        if (!first) first = static_cast<int32_t>(data);
        else *link = static_cast<int32_t>(data);
        std::memcpy(&at<uint8_t>(data + 0x10), list.data() + done, size);
        word(data) = static_cast<int32_t>((size + 15) >> 4 | (done + size == list.size() ? 0x60000000 : 0x20000000));  // volta ou segue
        link = &word(data + 4);
        next = (next + 1) % kPieces;
    }
    listOf(texture) = first;
}

}  // namespace

Piece jlh::app::g_extraPieces[kPieces - kGamePieces];

void jlh::app::forgetPieces() {
    for (int i = 0; i < kPieces; ++i) {
        const uint32_t texture = std::exchange(pieceAt(i).texture, 0);
        if (texture) listOf(texture) = 0;
    }
}

std::vector<uint8_t> jlh::app::decodeWorldTexture(uint32_t texture) {
    const uint32_t* source = &at<uint32_t>(at<uint32_t>(texture + 0x10));
    const uint8_t* const tables = &at<uint8_t>(*source++);
    const BlockDecoder blocks(tables);
    std::vector<uint8_t> list;
    put(list, registers(4), 0xE);
    put(list, uint64_t{1} << 48, 0x50), put(list, 0, 0x51), put(list, uint64_t{16} << 32 | 16, 0x52), put(list, 0, 0x53);  // o jogo põe o destino na hora do envio
    put(list, image(64), 0);
    list.insert(list.end(), tables, tables + 0x400);
    put(list, registers(1), 0xE);
    put(list, static_cast<uint64_t>((at<int16_t>(texture) + 0x7F) >> 7) << 48, 0x50);
    for (int8_t side[4]; std::memcpy(side, source, 4), side[0] != -1;) {
        ++source;
        const uint32_t left = static_cast<uint8_t>(side[0]), top = static_cast<uint8_t>(side[1]);
        const uint32_t columns = static_cast<uint32_t>(side[2] - side[0] + 1), rows = static_cast<uint32_t>(side[3] - side[1] + 1);
        put(list, registers(3), 0xE);
        put(list, columns * 8 | static_cast<uint64_t>(rows * 8) << 32, 0x52);
        put(list, static_cast<uint64_t>(left * 8) << 32 | static_cast<uint64_t>(top * 8) << 48, 0x51);
        put(list, 0, 0x53);
        put(list, image(rows * columns * 16), 0);
        for (uint32_t row = 0; row < rows; ++row) {
            const size_t start = list.size(), stride = columns * 32;
            list.resize(start + columns * 256);
            for (uint32_t column = 0; column < columns; ++column) {
                uint8_t pixels[256];
                blocks.decode(&at<uint8_t>(*source++), pixels);
                for (uint32_t line = 0; line < 8; ++line) std::memcpy(&list[start + line * stride + column * 32], pixels + 32 * line, 32);
            }
        }
    }
    return list;
}

extern "C" {

// Pede uma textura do cenário que ainda não está pronta.
void FUN_001b34b0(uint32_t texture, int32_t) {
    if (at<int8_t>(0x003F845C) || at<int8_t>(0x003F8470) || !word(0x003F8454) || listOf(texture)) return;
    store(texture, decodeWorldTexture(texture));
}
void FUN_001b3560(uint32_t texture) { release(texture); }  // a textura saiu da memória
void texture_thread_main(void*) {}  // a thread que fazia isto

}  // extern "C"
